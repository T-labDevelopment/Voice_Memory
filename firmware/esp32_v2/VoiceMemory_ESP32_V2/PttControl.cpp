#include "Board.h"
#include "AppConfig.h"
#include "PttControl.h"
#include "PttPolicy.h"
#include <esp_timer.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOS.h>
namespace PttControl {
namespace {
portMUX_TYPE lock=portMUX_INITIALIZER_UNLOCKED;
bool relayState=false,txState=false,monitorOk=false,tripped=false;
int64_t lastBeat=0,txStart=0;
esp_timer_handle_t timer=nullptr;
constexpr auto txPin=static_cast<gpio_num_t>(Board::AUTO_PTT);
constexpr auto micPin=static_cast<gpio_num_t>(Board::MIC_PTT);
void monitor(void*){
  const auto now=esp_timer_get_time();
  portENTER_CRITICAL(&lock);
  if(txState&&PttPolicy::trip(gpio_get_level(micPin)!=0,now,lastBeat,txStart,100000,1000LL*AppConfig::TxMaxMs)){
    gpio_set_level(txPin,0);txState=false;tripped=true;
  }
  portEXIT_CRITICAL(&lock);
}
}
bool begin(){
  safetyBegin();relayState=false;txState=false;tripped=false;lastBeat=esp_timer_get_time();
  esp_timer_create_args_t cfg{};cfg.callback=monitor;cfg.name="vm_ptt_guard";
  monitorOk=esp_timer_create(&cfg,&timer)==ESP_OK&&esp_timer_start_periodic(timer,5000)==ESP_OK;
  return monitorOk;
}
void relay(bool on){
  if(!on)requestTx(false,false);
  digitalWrite(Board::RELAY,on?HIGH:LOW);
  portENTER_CRITICAL(&lock);relayState=on;portEXIT_CRITICAL(&lock);
}
bool requestTx(bool on,bool permitted){
  const auto now=esp_timer_get_time();
  portENTER_CRITICAL(&lock);
  const bool allowed=on&&PttPolicy::allow(permitted,relayState,gpio_get_level(micPin)!=0,monitorOk)&&!tripped;
  gpio_set_level(txPin,allowed?1:0);
  if(allowed&&!txState)txStart=now;
  txState=allowed;portEXIT_CRITICAL(&lock);
  return !on||allowed;
}
void off(){requestTx(false,false);relay(false);}
bool relayOn(){portENTER_CRITICAL(&lock);const bool v=relayState;portEXIT_CRITICAL(&lock);return v;}
bool txOn(){portENTER_CRITICAL(&lock);const bool v=txState;portEXIT_CRITICAL(&lock);return v;}
void heartbeat(){const auto now=esp_timer_get_time();portENTER_CRITICAL(&lock);lastBeat=now;portEXIT_CRITICAL(&lock);}
bool takeTrip(){portENTER_CRITICAL(&lock);const bool v=tripped;tripped=false;portEXIT_CRITICAL(&lock);return v;}
}
