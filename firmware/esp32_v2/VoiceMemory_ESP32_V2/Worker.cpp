#include "Worker.h"
#include "AudioCapture.h"
#include "AudioPlayback.h"
#include "WaveformMonitor.h"
#include <atomic>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
namespace Worker {
namespace {
std::atomic<Stage> stage{Stage::Idle};
std::atomic<bool> go{false},cancelFlag{false},endFlag{false};
std::atomic<uint32_t> progressCount{0};
TaskHandle_t task=nullptr;
Kind kind=Kind::Play; uint8_t slot=0; uint32_t seconds=0;
bool ok=false,stopped=false; const char* message="IDLE";
bool awaitStart() {
  stage.store(Stage::Ready);
  while(!go.load() && !cancelFlag.load()) vTaskDelay(1);
  if(cancelFlag.load()) return false;
  stage.store(Stage::Running); return true;
}
bool cancelled(){return cancelFlag.load();}
bool recordEnd(){return endFlag.load();}
void progress(uint32_t n){progressCount.store(n);}
void saving(){stage.store(Stage::Saving);}
const AudioHooks hooks{awaitStart,cancelled,recordEnd,progress,saving};
void run(void*) {
  for(;;) {
    ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
    uint32_t n=0;
    WaveformMonitor::begin(kind==Kind::Record?WaveformMonitor::Source::Capture:WaveformMonitor::Source::Playback);
    if(kind==Kind::Record) {
      const auto r=AudioCapture::record(slot,seconds,n,&hooks);
      ok=r==AudioCapture::Result::Ok; stopped=r==AudioCapture::Result::Stopped; message=AudioCapture::text(r);
    } else {
      const auto r=AudioPlayback::play(slot,n,&hooks);
      ok=r==AudioPlayback::Result::Ok; stopped=r==AudioPlayback::Result::Stopped; message=AudioPlayback::text(r);
    }
    progressCount.store(n); stage.store(Stage::Done);
  }
}
}
bool begin(){return task || xTaskCreatePinnedToCore(run,"voice_io",8192,nullptr,2,&task,0)==pdPASS;}
bool launch(Kind k,uint8_t s,uint32_t sec) {
  if(!task || stage.load()!=Stage::Idle) return false;
  kind=k; slot=s; seconds=sec; go=false; cancelFlag=false; endFlag=false; progressCount=0;
  stage.store(Stage::Preparing); xTaskNotifyGive(task); return true;
}
Status status() {
  const auto s=stage.load();
  if(s==Stage::Done) return {s,progressCount.load(),ok,stopped,message};
  return {s,progressCount.load(),false,false,""};
}
void start(){go=true;}
void cancel(){cancelFlag=true;}
void endRecord(){endFlag=true;}
bool busy(){return stage.load()!=Stage::Idle;}
void acknowledge(){if(stage.load()==Stage::Done) stage.store(Stage::Idle);}
}
