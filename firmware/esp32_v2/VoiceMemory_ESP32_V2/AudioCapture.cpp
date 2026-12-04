#include "Board.h"
#include "AudioCapture.h"
#include "Storage.h"
#include "WaveformMonitor.h"
#include <esp_adc/adc_continuous.h>
#include <esp_attr.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <esp32-hal-periman.h>
#include <soc/soc_caps.h>
#include <sdkconfig.h>
#include <string.h>
namespace AudioCapture {
namespace {
constexpr uint32_t AdcRate=32000, Decimation=4, Pool=32768, Frame=512, Block=1024, RamLimit=64000;
static_assert(AdcRate/Decimation==Board::SAMPLE_RATE,"sample rate");
DRAM_ATTR volatile bool overflow=false;
bool IRAM_ATTR overflowEvent(adc_continuous_handle_t,const adc_continuous_evt_data_t*,void*) {
  overflow=true; return false;
}
bool stopRequested() { return digitalRead(Board::WAKE)==LOW; }
struct Driver {
  adc_continuous_handle_t h=nullptr; bool running=false;
  bool close() {
    bool ok=true;
    if(running) { ok=adc_continuous_stop(h)==ESP_OK; running=false; }
    if(h) { ok=(adc_continuous_deinit(h)==ESP_OK)&&ok; h=nullptr; }
    return ok;
  }
  ~Driver(){ close(); }
};
}
bool flashSafe() {
#if defined(CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE) && CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE
  return true;
#else
  return false;
#endif
}
const char* text(Result r) {
  switch(r) {
    case Result::Ok:return "OK";case Result::Invalid:return "INVALID";
    case Result::Unsupported:return "SDK ADC ISR NOT IRAM SAFE: MAX 8s RAM";
    case Result::Memory:return "RAM ALLOCATION ERROR";case Result::Storage:return "FLASH ERROR";
    case Result::Adc:return "ADC DRIVER ERROR";case Result::Overflow:return "ADC OVERFLOW";
    case Result::Stopped:return "STOPPED: NOT SAVED";case Result::Timing:return "ADC TIMING ERROR";
  } return "UNKNOWN";
}
Result record(uint8_t slot,uint32_t seconds,uint32_t& saved,const AudioHooks* hooks) {
  saved=0; if(!hooks) safetyHoldOff();
  const auto cancelled=[&](){return hooks ? hooks->cancelled() : stopRequested();};
  if(slot>=VoiceStorage::Slots || !seconds || seconds>Board::RECORD_LIMIT_S) return Result::Invalid;
  const uint32_t target=seconds*Board::SAMPLE_RATE;
  const bool streaming=flashSafe();
  if(!streaming && target>RamLimit) return Result::Unsupported;
  const size_t capacity=streaming?Block:target;
  auto* pcm=static_cast<uint8_t*>(heap_caps_malloc(capacity,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT));
  if(!pcm) return Result::Memory;
  VoiceStorage::Writer writer{};
  Result result=Result::Ok;
  // No erase or CRC scan while ADC running. In fallback no writes until ADC stops.
  if(!VoiceStorage::prepare(writer,slot,target,hooks?hooks->cancelled:nullptr)) result=cancelled()?Result::Stopped:Result::Storage;
  Driver d;
  if(result==Result::Ok && (!perimanClearPinBus(Board::AUDIO_ADC)||!perimanClearPinBus(Board::USB_ADC))) result=Result::Adc;
  if(result==Result::Ok) {
    adc_continuous_handle_cfg_t hc{}; hc.max_store_buf_size=Pool; hc.conv_frame_size=Frame;
    if(adc_continuous_new_handle(&hc,&d.h)!=ESP_OK) result=Result::Adc;
  }
  if(result==Result::Ok) {
    adc_digi_pattern_config_t pat{};
    pat.atten=ADC_ATTEN_DB_12; pat.channel=ADC_CHANNEL_4; pat.unit=ADC_UNIT_1; pat.bit_width=ADC_BITWIDTH_12;
    adc_continuous_config_t cfg{}; cfg.sample_freq_hz=AdcRate; cfg.conv_mode=ADC_CONV_SINGLE_UNIT_1;
    cfg.format=ADC_DIGI_OUTPUT_FORMAT_TYPE1; cfg.pattern_num=1; cfg.adc_pattern=&pat;
    adc_continuous_evt_cbs_t cb{}; cb.on_pool_ovf=overflowEvent; overflow=false;
    if(adc_continuous_config(d.h,&cfg)!=ESP_OK || adc_continuous_register_event_callbacks(d.h,&cb,nullptr)!=ESP_OK) result=Result::Adc;
  }
  if(result==Result::Ok) {
    if(cancelled() || (hooks && !hooks->awaitStart()) || cancelled()) result=Result::Stopped;
    else if(adc_continuous_start(d.h)!=ESP_OK) result=Result::Adc;
    else d.running=true;
  }
  const int64_t start=esp_timer_get_time();
  uint32_t total=0, sum=0, sub=0, used=0; bool ended=false;
  // Slow DC tracking (roughly 0.5s) in 12-bit fixed-point. Bench calibration still required.
  int32_t dcQ8=2048L*256; bool first=true;
  alignas(4) uint8_t raw[Frame];
  while(result==Result::Ok && total<target) {
    if(cancelled()) { result=Result::Stopped; break; }
    if(hooks && hooks->recordEnd()) { ended=true; break; }
    if(overflow) { result=Result::Overflow; break; }
    uint32_t n=0;
    const esp_err_t e=adc_continuous_read(d.h,raw,sizeof(raw),&n,100);
    if(e!=ESP_OK || !n || n%SOC_ADC_DIGI_RESULT_BYTES) {
      result=overflow||e==ESP_ERR_INVALID_STATE?Result::Overflow:Result::Adc; break;
    }
    for(uint32_t i=0;i<n && total<target;i+=SOC_ADC_DIGI_RESULT_BYTES) {
      adc_digi_output_data_t v{}; memcpy(&v,raw+i,SOC_ADC_DIGI_RESULT_BYTES);
      if(v.type1.channel!=ADC_CHANNEL_4) { result=Result::Adc; break; }
      sum+=v.type1.data;
      if(++sub<Decimation) continue;
      const int32_t sample=int32_t(sum/Decimation); sum=0; sub=0;
      if(first) { dcQ8=sample*256; first=false; }
      dcQ8+=(sample*256-dcQ8)/4096;
      const int32_t out=128+(sample-(dcQ8/256))/16;
      pcm[used++]=uint8_t(out<0?0:(out>255?255:out)); ++total;
      if(hooks) WaveformMonitor::push(pcm[used-1]);
      if(streaming && used==Block) {
        if(!VoiceStorage::append(writer,pcm,used)) { result=Result::Storage; break; }
        used=0;
      }
    }
    if(hooks) hooks->progress(total);
    // Overall cadence guard catches substantial loss even if the ISR cannot report it.
    const int64_t expected=int64_t(total)*125;
    const int64_t elapsed=esp_timer_get_time()-start;
    if(result==Result::Ok && elapsed>expected+200000+expected/50) result=Result::Timing;
  }
  const int64_t elapsed=esp_timer_get_time()-start;
  const bool stoppedCleanly=d.close();
  if(result==Result::Ok && !stoppedCleanly) result=Result::Adc;
  if(result==Result::Ok && overflow) result=Result::Overflow;
  const int64_t nominal=int64_t(total)*125;
  if(result==Result::Ok && ((!ended && total!=target) || total==0 || elapsed<nominal-nominal/50-100000)) result=Result::Timing;
  if(result==Result::Ok && cancelled()) result=Result::Stopped;
  if(result==Result::Ok && hooks) hooks->saving();
  if(result==Result::Ok && used && !VoiceStorage::append(writer,pcm,used)) result=Result::Storage;
  if(result==Result::Ok) {
    if(VoiceStorage::finish(writer)) saved=total; else result=Result::Storage;
  }
  VoiceStorage::abort(writer); heap_caps_free(pcm); if(!hooks) safetyHoldOff(); return result;
}
}
