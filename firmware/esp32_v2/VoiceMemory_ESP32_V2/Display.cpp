#include "Display.h"
#include "Board.h"
#include "TfLabLogo128.h"
#include "WaveformMonitor.h"
#include "DisplayOrientation.h"
#include <Preferences.h>
#include <atomic>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <stdio.h>
#include <string.h>
namespace Display {
namespace {
SPIClass bus(VSPI);
Adafruit_ST7789 tft(&bus,Board::TFT_CS,Board::TFT_DC,Board::TFT_RST);
QueueHandle_t frames=nullptr;TaskHandle_t task=nullptr;
std::atomic<bool> startupReady{false};
constexpr uint32_t SplashMs=1500;
uint8_t rotation=DisplayOrientation::DefaultRotation;
uint8_t rotationRequest(){
  return DisplayOrientation::requested(digitalRead(Board::REC)==LOW,
    digitalRead(Board::M1)==LOW,digitalRead(Board::M2)==LOW,
    digitalRead(Board::M3)==LOW,digitalRead(Board::M4)==LOW);
}
struct UiCache {
  char header[41]{},time[41]{},level[41]{},note[41]{},limit[41]{},status1[41]{},status2[41]{};
  uint32_t progress=0;
  bool initialized=false,active=false,wavePainted=false,waveLive=false,waveRec=false;
  Waveform::EnvelopeFrame wave{};
} ui;
// Use the built-in fixed-width font with an opaque background. Pad every field
// to overwrite old text, and skip unchanged fields. Never clear the full UI
// between frames. Cache is owned exclusively by the TFT task.
void field(int x,int y,uint8_t size,uint16_t fg,uint16_t bg,
           const char* value,int width,char (&cache)[41]){
  char padded[41];
  snprintf(padded,sizeof(padded),"%-*.*s",width,width,value);
  if(!strcmp(padded,cache))return;
  memcpy(cache,padded,strlen(padded)+1);
  tft.setTextSize(size);tft.setTextColor(fg,bg);tft.setCursor(x,y);tft.print(padded);
}
void drawWaveform(bool recording){
  const auto source=recording?WaveformMonitor::Source::Capture:WaveformMonitor::Source::Playback;
  Waveform::EnvelopeFrame f{};const bool live=WaveformMonitor::read(source,f);
  const uint16_t color=recording?ST77XX_GREEN:ST77XX_CYAN;
  char level[16];
  if(live)snprintf(level,sizeof(level),"%s %u%%",recording?"IN":"OUT",(unsigned(f.peak)*100+64)/128);
  else snprintf(level,sizeof(level),"%s --",recording?"IN":"OUT");
  field(5,49,1,color,ST77XX_BLACK,level,10,ui.level);
  if(ui.wavePainted&&ui.waveLive==live&&ui.waveRec==recording&&
     (!live||!memcmp(&f,&ui.wave,sizeof(f))))return;
  // Draw six complete RGB565 rows at a time, including background and trace.
  // No separate erase pass. Only 1,944 bytes of static scratch RAM.
  constexpr int x=74,y=29,w=162,h=30,rows=6;
  static uint16_t tile[w*rows];
  for(int start=0;start<h;start+=rows){
    for(int j=0;j<rows;++j){
      const int yy=start+j;
      for(int i=0;i<w;++i)tile[j*w+i]=(yy==0||yy==h-1||i==0||i==w-1)?0x632C:
        (yy==15?0x4208:ST77XX_BLACK);
      if(live)for(unsigned i=Waveform::Bins-f.count;i<Waveform::Bins;++i){
        const int top=1+(255-int(f.hi[i]))*27/255;
        const int bottom=1+(255-int(f.lo[i]))*27/255;
        if(yy>=top&&yy<=bottom)tile[j*w+1+2*i]=color;
      }
    }
    tft.drawRGBBitmap(x,y+start,tile,w,rows);
  }
  ui.wavePainted=true;ui.waveLive=live;ui.waveRec=recording;ui.wave=f;
}
void draw(const Frame& f){
  const bool recording=!strcmp(f.state,"REC"),playing=!strcmp(f.state,"PLAY");
  const bool active=recording||playing;
  if(!ui.initialized){
    tft.fillRect(0,0,240,26,ST77XX_BLUE);
    tft.drawRect(5,61,230,12,ST77XX_WHITE);
    ui.initialized=true;
  }
  char buf[48];
  snprintf(buf,sizeof(buf),"M%u  %s",unsigned(f.slot+1),f.state);
  field(5,5,2,ST77XX_WHITE,ST77XX_BLUE,buf,19,ui.header);
  if(active!=ui.active){
    // Only a layout transition needs to erase the former time/waveform region.
    tft.fillRect(0,28,240,32,ST77XX_BLACK);
    ui.time[0]=ui.level[0]=0;ui.wavePainted=false;ui.active=active;
  }
  const uint32_t s=f.samples/8000;
  snprintf(buf,sizeof(buf),"%02lu:%02lu",(unsigned long)(s/60),(unsigned long)(s%60));
  field(5,31,active?2:3,ST77XX_WHITE,ST77XX_BLACK,buf,5,ui.time);
  if(active)drawWaveform(recording);
  uint32_t w=f.limit?uint32_t(uint64_t(f.samples)*228/f.limit):0;if(w>228)w=228;
  if(w>ui.progress)tft.fillRect(6+ui.progress,62,w-ui.progress,10,ST77XX_GREEN);
  else if(w<ui.progress)tft.fillRect(6+w,62,ui.progress-w,10,ST77XX_BLACK);
  ui.progress=w;
  field(5,78,1,ST77XX_WHITE,ST77XX_BLACK,f.note,39,ui.note);
  snprintf(buf,sizeof(buf),"LIMIT %lus  %s",(unsigned long)(f.limit/8000),f.txAllowed?"TX ENABLED":"TX INHIBIT");
  field(5,92,1,ST77XX_WHITE,ST77XX_BLACK,buf,39,ui.limit);
  snprintf(buf,sizeof(buf),"AUTO:%s MIC:%s LOOP:%s",f.tx?"ON":"OFF",f.mic?"ON":"OFF",f.loop?"ON":"OFF");
  field(5,108,1,ST77XX_WHITE,ST77XX_BLACK,buf,39,ui.status1);
  snprintf(buf,sizeof(buf),"RELAY CMD:%s USB:%s",f.relay?"ON":"OFF",f.usbKnown?(f.usb?"ON":"OFF"):"?");
  field(5,121,1,ST77XX_WHITE,ST77XX_BLACK,buf,39,ui.status2);
}
void render(void*){
  Frame f{};pinMode(Board::TFT_BL,OUTPUT);digitalWrite(Board::TFT_BL,LOW);
  bus.begin(Board::TFT_SCLK,-1,Board::TFT_MOSI,Board::TFT_CS);
  tft.init(135,240);tft.setRotation(rotation);tft.setTextWrap(false);tft.fillScreen(ST77XX_BLACK);
  const int16_t x=(tft.width()-kTfLabLogoWidth)/2;
  const int16_t y=(tft.height()-kTfLabLogoHeight)/2;
  tft.drawRGBBitmap(x,y,kTfLabLogo128x128,kTfLabLogoWidth,kTfLabLogoHeight);
  digitalWrite(Board::TFT_BL,HIGH);
  vTaskDelay(pdMS_TO_TICKS(SplashMs));
  if(xQueueReceive(frames,&f,portMAX_DELAY)==pdTRUE){
    tft.fillScreen(ST77XX_BLACK);
    draw(f);
    startupReady.store(true);
  }
  for(;;)if(xQueueReceive(frames,&f,portMAX_DELAY)==pdTRUE)draw(f);
}
}
void configureOrientationAtBoot(){
  // Runs before either normal or web mode starts, while PTT outputs are LOW.
  const uint8_t keys[]={Board::REC,Board::M1,Board::M2,Board::M3,Board::M4};
  for(auto key:keys)pinMode(key,INPUT_PULLUP);
  uint8_t choice=rotationRequest();
  if(choice){delay(40);if(rotationRequest()!=choice)choice=0;}
  Preferences prefs;
  rotation=DisplayOrientation::DefaultRotation;
  if(prefs.begin("voicedisp",true)){
    rotation=DisplayOrientation::valid(prefs.getUChar("rotation",rotation));prefs.end();
  }
  if(choice&&choice!=rotation){
    rotation=choice;
    bool saved=false;
    if(prefs.begin("voicedisp",false)){
      saved=prefs.putUChar("rotation",rotation)==sizeof(uint8_t);prefs.end();
    }
    Serial.println(saved?"TFT rotation saved":"TFT rotation not saved (NVS error)");
  }
  Serial.printf("TFT rotation=%u (240x135)\n",unsigned(rotation));
}
bool begin(){frames=xQueueCreate(1,sizeof(Frame));return frames&&xTaskCreatePinnedToCore(render,"voice_tft",6144,nullptr,1,&task,0)==pdPASS;}
bool ready(){return startupReady.load();}
void post(const Frame& f){if(frames)xQueueOverwrite(frames,&f);}
}
