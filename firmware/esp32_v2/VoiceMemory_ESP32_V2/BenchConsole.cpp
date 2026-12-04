#include "Board.h"
#include "BenchConsole.h"
#include "AudioBench.h"
#include "Storage.h"
#include "AudioCapture.h"
#include "AudioPlayback.h"
#include <stdlib.h>
#include <string.h>
namespace {
uint8_t pcm[AudioBench::Samples];
uint32_t samples=0;
char line[32]; size_t used=0; bool overflow=false;
void command(const char* cmd) {
  safetyHoldOff();
  if(!strcmp(cmd,"help")) Serial.println("help | capture | play | info | save1..save4 | load1..load4 | rec1 8..rec4 120 | play1..play4");
  else if(!strncmp(cmd,"rec",3) && strlen(cmd)>=6 && cmd[3]>='1' && cmd[3]<='4' && cmd[4]==' ') {
    char* end=nullptr; const unsigned long sec=strtoul(cmd+5,&end,10);
    if(end==cmd+5 || *end || sec==0 || sec>Board::RECORD_LIMIT_S) { Serial.println("INVALID SECONDS 1..120"); return; }
    Serial.println("RECORD BENCH: erasing inactive bank; then capture; WAKE aborts during capture");
    uint32_t n=0; const auto r=AudioCapture::record(cmd[3]-'1',sec,n);
    Serial.printf("REC %s saved=%lu\n",AudioCapture::text(r),(unsigned long)n);
  } else if(!strncmp(cmd,"play",4) && strlen(cmd)==5 && cmd[4]>='1' && cmd[4]<='4') {
    uint32_t n=0; const auto r=AudioPlayback::play(cmd[4]-'1',n);
    Serial.printf("PLAY %s queued=%lu\n",AudioPlayback::text(r),(unsigned long)n);
  }
  else if(!strcmp(cmd,"capture")) {
    Serial.println("CAPTURE 1s RAM only");
    Serial.println(AudioBench::capture(pcm,samples)?"CAPTURE OK":"CAPTURE TIMING/ADC ERROR");
  } else if(!strcmp(cmd,"play")) {
    Serial.println(AudioBench::play(pcm,samples)?"DAC PLAY OK":"DAC PLAY ABORT/EMPTY");
  } else if(!strcmp(cmd,"info")) {
    for(uint8_t s=0;s<VoiceStorage::Slots;s++) {
      VoiceStorage::Info i{};
      if(!VoiceStorage::info(s,i)) Serial.printf("M%u IO/PARTITION ERROR\n",s+1);
      else Serial.printf("M%u %s samples=%lu generation=%lu\n",s+1,i.valid?"VALID":"EMPTY",(unsigned long)i.samples,(unsigned long)i.generation);
    }
  } else if(strlen(cmd)==5 && cmd[4]>='1' && cmd[4]<='4') {
    const uint8_t slot=cmd[4]-'1';
    if(!strncmp(cmd,"save",4)) Serial.println(samples && VoiceStorage::save(slot,pcm,samples)?"SAVE VERIFIED":"SAVE ERROR/EMPTY RAM");
    else if(!strncmp(cmd,"load",4)) {
      Serial.println(VoiceStorage::load(slot,pcm,sizeof(pcm),samples)?"LOAD OK":"LOAD ERROR/EMPTY/OVER 1s");
    } else Serial.println("UNKNOWN COMMAND");
  } else Serial.println("UNKNOWN COMMAND");
  safetyHoldOff();
}
}
void benchBegin() {
  Serial.println(VoiceStorage::begin()?"VOICE PARTITION OK":"VOICE PARTITION INVALID: WRITES BLOCKED");
  Serial.printf("ADC ISR IRAM SAFE=%s\n",AudioCapture::flashSafe()?"YES: STREAM CANDIDATE":"NO: RAM MAX 8s");
  Serial.println("BENCH ONLY: disconnect radio; K1 and AUTO PTT remain OFF. Type help.");
}
void benchUpdate() {
  while(Serial.available()) {
    const int c=Serial.read();
    if(c=='\r') continue;
    if(c=='\n') {
      if(!overflow && used) { line[used]=0; command(line); }
      else if(overflow) Serial.println("COMMAND TOO LONG");
      used=0; overflow=false;
    } else if(!overflow && used<sizeof(line)-1) line[used++]=char(c);
    else overflow=true;
  }
}
