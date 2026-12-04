#include "Board.h"
#include "AudioBench.h"
#include <esp_timer.h>
namespace AudioBench {
namespace {
constexpr int64_t PeriodUs=1000000/Board::SAMPLE_RATE;
static_assert(1000000%Board::SAMPLE_RATE==0,"integer period required");
bool waitSample(int64_t due) {
  int64_t now;
  do { now=esp_timer_get_time(); } while(now<due);
  return now-due<PeriodUs;
}
}
bool capture(uint8_t* pcm,uint32_t& count) {
  count=0; if(!pcm) return false;
  safetyHoldOff();
  int64_t due=esp_timer_get_time()+PeriodUs;
  uint32_t sum=0;
  for(uint32_t i=0;i<Samples;i++,due+=PeriodUs) {
    if(!waitSample(due)) return false;
    const int raw=analogRead(Board::AUDIO_ADC);
    if(raw<0 || raw>4095 || esp_timer_get_time()>=due+PeriodUs) return false;
    pcm[i]=uint8_t(raw>>4); sum+=pcm[i];
  }
  // Bench only: remove estimated DC bias, then clip to unsigned PCM.
  const int center=int(sum/Samples);
  for(uint32_t i=0;i<Samples;i++) {
    int v=int(pcm[i])-center+128;
    pcm[i]=uint8_t(v<0?0:(v>255?255:v));
  }
  count=Samples; return true;
}
bool play(const uint8_t* pcm,uint32_t count) {
  if(!pcm || count==0 || count>Samples) return false;
  safetyHoldOff();
  int64_t due=esp_timer_get_time()+PeriodUs;
  bool ok=true;
  for(uint32_t i=0;i<count;i++,due+=PeriodUs) {
    if(digitalRead(Board::MIC_PTT)==HIGH || !waitSample(due)) { ok=false; break; }
    dacWrite(Board::AUDIO_DAC,pcm[i]);
    if(esp_timer_get_time()>=due+PeriodUs) { ok=false; break; }
  }
  dacWrite(Board::AUDIO_DAC,128);
  dacDisable(Board::AUDIO_DAC);
  safetyHoldOff(); return ok;
}
}
