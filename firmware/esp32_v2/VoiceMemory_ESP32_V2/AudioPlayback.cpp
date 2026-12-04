#include "Board.h"
#include "AudioPlayback.h"
#include "Storage.h"
#include "WaveformMonitor.h"
#include <driver/dac_continuous.h>
#include <esp32-hal-periman.h>
#include <sdkconfig.h>
#include <string.h>
namespace AudioPlayback {
namespace {
constexpr size_t Chunk=128, Descriptors=6, DmaBytes=256;
bool stopRequested() { return digitalRead(Board::MIC_PTT)==HIGH || digitalRead(Board::WAKE)==LOW; }
bool output(dac_continuous_handle_t h,uint8_t* pcm,size_t n) {
  size_t sent=0;
#if defined(CONFIG_DAC_DMA_AUTO_16BIT_ALIGN) && CONFIG_DAC_DMA_AUTO_16BIT_ALIGN
  return dac_continuous_write(h,pcm,n,&sent,100)==ESP_OK && sent==n;
#else
  uint16_t data[Chunk];
  if(n>Chunk) return false;
  for(size_t i=0;i<n;i++) data[i]=uint16_t(pcm[i])<<8;
  return dac_continuous_write(h,reinterpret_cast<uint8_t*>(data),n*2,&sent,100)==ESP_OK && sent==n*2;
#endif
}
}
const char* text(Result r) {
  switch(r) {case Result::Ok:return "OK";case Result::Storage:return "FLASH ERROR/EMPTY";
    case Result::Dac:return "DAC ERROR";case Result::Stopped:return "STOPPED";}
  return "UNKNOWN";
}
Result play(uint8_t slot,uint32_t& queued,const AudioHooks* hooks) {
  queued=0; if(!hooks) safetyHoldOff();
  const auto cancelled=[&](){return hooks ? hooks->cancelled() || stopRequested() : stopRequested();};
  if(cancelled()) return Result::Stopped;
  VoiceStorage::Reader reader{};
  if(!VoiceStorage::openRead(reader,slot)) return Result::Storage;
  dac_continuous_handle_t h=nullptr;
  bool enabled=false;
  Result result=Result::Ok;
  if(!perimanClearPinBus(Board::AUDIO_DAC)) result=Result::Dac;
  dac_continuous_config_t cfg{};
  cfg.chan_mask=DAC_CHANNEL_MASK_CH0; cfg.desc_num=Descriptors; cfg.buf_size=DmaBytes;
  cfg.freq_hz=Board::SAMPLE_RATE; cfg.offset=0; cfg.clk_src=DAC_DIGI_CLK_SRC_APLL; cfg.chan_mode=DAC_CHANNEL_MODE_SIMUL;
  if(result==Result::Ok && dac_continuous_new_channels(&cfg,&h)!=ESP_OK) result=Result::Dac;
  if(result==Result::Ok) {
    if(dac_continuous_enable(h)!=ESP_OK) result=Result::Dac; else enabled=true;
  }
  if(result==Result::Ok && hooks && (!hooks->awaitStart() || cancelled())) result=Result::Stopped;
  uint8_t pcm[Chunk];
  while(result==Result::Ok && reader.cursor<reader.count) {
    if(cancelled()) { result=Result::Stopped; break; }
    size_t n=0;
    if(!VoiceStorage::read(reader,pcm,sizeof(pcm),n)||!n) { result=Result::Storage; break; }
    if(!output(h,pcm,n)) { result=Result::Dac; break; }
    if(hooks) WaveformMonitor::push(pcm,n); // successfully queued PCM, not analog feedback
    queued+=n; if(hooks) hooks->progress(queued);
  }
  // Finish queued audio with silence; DMA write returns after queuing, not after output.
  if(result==Result::Ok) {
    memset(pcm,128,sizeof(pcm));
    for(size_t i=0;i<Descriptors && result==Result::Ok;i++) {
      if(cancelled()) result=Result::Stopped;
      else if(!output(h,pcm,sizeof(pcm))) result=Result::Dac;
    }
    const uint32_t start=millis();
    while(result==Result::Ok && uint32_t(millis()-start)<110) {
      if(cancelled()) result=Result::Stopped; else delay(1);
    }
  }
  if(enabled && dac_continuous_disable(h)!=ESP_OK && result==Result::Ok) result=Result::Dac;
  if(h && dac_continuous_del_channels(h)!=ESP_OK && result==Result::Ok) result=Result::Dac;
  VoiceStorage::closeRead(reader); if(!hooks) safetyHoldOff(); return result;
}
}
