#include "Display.h"
#include "Board.h"
#include "TfLabLogo128.h"
#include "WaveformMonitor.h"
#include <atomic>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <string.h>
namespace Display {
namespace {
SPIClass bus(VSPI);
Adafruit_ST7789 tft(&bus,Board::TFT_CS,Board::TFT_DC,Board::TFT_RST);
QueueHandle_t frames=nullptr;TaskHandle_t task=nullptr;
std::atomic<bool> startupReady{false};
constexpr uint32_t SplashMs=1500;
void drawWaveform(bool recording){
  const auto source=recording?WaveformMonitor::Source::Capture:WaveformMonitor::Source::Playback;
  Waveform::EnvelopeFrame f{};const bool live=WaveformMonitor::read(source,f);
  constexpr int x=74,y=29,w=162,h=30,mid=44;
  tft.drawRect(x,y,w,h,0x632C);
  tft.drawFastHLine(x+1,mid,w-2,0x4208);
  tft.setTextSize(1);tft.setCursor(5,49);
  const uint16_t color=recording?ST77XX_GREEN:ST77XX_CYAN;
  tft.setTextColor(color);
  if(live){
    tft.printf("%s %u%%",recording?"IN":"OUT",(unsigned(f.peak)*100+64)/128);
    // Fixed PCM full-scale, no auto-gain. Draw the min/max in each 2.5ms bin.
    for(unsigned i=Waveform::Bins-f.count;i<Waveform::Bins;++i){
      const int top=30+(255-int(f.hi[i]))*27/255;
      const int bottom=30+(255-int(f.lo[i]))*27/255;
      tft.drawFastVLine(x+1+2*i,top,bottom-top+1,color);
    }
  }else tft.print(recording?"IN --":"OUT --");
  tft.setTextColor(ST77XX_WHITE);
}
void draw(const Frame& f){
  tft.fillRect(0,0,240,26,ST77XX_BLUE);tft.setTextColor(ST77XX_WHITE);tft.setTextSize(2);
  tft.setCursor(5,5);tft.printf("M%u  %s",unsigned(f.slot+1),f.state);
  tft.fillRect(0,28,240,77,ST77XX_BLACK);
  const bool recording=!strcmp(f.state,"REC"),playing=!strcmp(f.state,"PLAY");
  tft.setTextSize(recording||playing?2:3);tft.setCursor(5,31);uint32_t s=f.samples/8000;
  tft.printf("%02lu:%02lu",(unsigned long)(s/60),(unsigned long)(s%60));
  if(recording||playing)drawWaveform(recording);
  tft.drawRect(5,61,230,12,ST77XX_WHITE);
  uint32_t w=f.limit?uint32_t(uint64_t(f.samples)*228/f.limit):0;if(w>228)w=228;
  if(w)tft.fillRect(6,62,w,10,ST77XX_GREEN);
  tft.setTextSize(1);tft.setCursor(5,78);tft.print(f.note);
  tft.setCursor(5,92);tft.printf("LIMIT %lus  %s",(unsigned long)(f.limit/8000),f.txAllowed?"TX ENABLED":"TX INHIBIT");
  tft.fillRect(0,106,240,29,ST77XX_BLACK);tft.setTextSize(1);tft.setCursor(5,108);
  tft.printf("AUTO:%s MIC:%s LOOP:%s",f.tx?"ON":"OFF",f.mic?"ON":"OFF",f.loop?"ON":"OFF");
  tft.setCursor(5,121);tft.printf("RELAY CMD:%s USB:%s",f.relay?"ON":"OFF",f.usbKnown?(f.usb?"ON":"OFF"):"?");
}
void render(void*){
  Frame f{};pinMode(Board::TFT_BL,OUTPUT);digitalWrite(Board::TFT_BL,LOW);
  bus.begin(Board::TFT_SCLK,-1,Board::TFT_MOSI,Board::TFT_CS);
  tft.init(135,240);tft.setRotation(3);tft.setTextWrap(false);tft.fillScreen(ST77XX_BLACK);
  const int16_t x=(tft.width()-kTfLabLogoWidth)/2;
  const int16_t y=(tft.height()-kTfLabLogoHeight)/2;
  tft.drawRGBBitmap(x,y,kTfLabLogo128x128,kTfLabLogoWidth,kTfLabLogoHeight);
  digitalWrite(Board::TFT_BL,HIGH);
  vTaskDelay(pdMS_TO_TICKS(SplashMs));
  // Keep the logo until the first real state frame is available.
  if(xQueueReceive(frames,&f,portMAX_DELAY)==pdTRUE){
    tft.fillScreen(ST77XX_BLACK);
    draw(f);
    startupReady.store(true);
  }
  for(;;)if(xQueueReceive(frames,&f,portMAX_DELAY)==pdTRUE)draw(f);
}
}
bool begin(){frames=xQueueCreate(1,sizeof(Frame));return frames&&xTaskCreatePinnedToCore(render,"voice_tft",6144,nullptr,1,&task,0)==pdPASS;}
bool ready(){return startupReady.load();}
void post(const Frame& f){if(frames)xQueueOverwrite(frames,&f);}
}
