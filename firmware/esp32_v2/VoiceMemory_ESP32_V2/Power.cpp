#include "Power.h"
#include "Board.h"
#include "AppConfig.h"
#include "PttControl.h"
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>
namespace Power {
namespace {
Usb state=Usb::Unknown,candidate=Usb::Unknown;
uint8_t stable=0;uint32_t last=0,mv=0;
constexpr gpio_num_t heldPins[]={static_cast<gpio_num_t>(Board::AUTO_PTT),
  static_cast<gpio_num_t>(Board::RELAY),static_cast<gpio_num_t>(Board::TFT_BL)};
constexpr auto wakePin=static_cast<gpio_num_t>(Board::WAKE);
int64_t readUsb(){
  analogReadResolution(12);analogSetPinAttenuation(Board::USB_ADC,ADC_11db);
  return static_cast<int64_t>(analogReadMilliVolts(Board::USB_ADC));
}
bool released(){return digitalRead(Board::WAKE)==HIGH&&digitalRead(Board::MIC_PTT)==LOW;}
void undoSleepPreparation(){
  gpio_deep_sleep_hold_dis();
  for(auto pin:heldPins)gpio_hold_dis(pin);
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_EXT0);
  rtc_gpio_deinit(wakePin);
  pinMode(Board::WAKE,INPUT);
  safetyHoldOff();
  digitalWrite(Board::TFT_BL,HIGH);
}
}
void restoreAfterWake(){
  // Configure known LOW output values before releasing any retained pads.
  for(auto pin:heldPins){
    digitalWrite(uint8_t(pin),LOW);pinMode(uint8_t(pin),OUTPUT);digitalWrite(uint8_t(pin),LOW);
  }
  gpio_deep_sleep_hold_dis();
  for(auto pin:heldPins)gpio_hold_dis(pin);
  safetyHoldOff();
  const auto cause=esp_sleep_get_wakeup_cause();
  if(cause==ESP_SLEEP_WAKEUP_EXT0){
    // EXT0 leaves the pad in RTC mode. Restore the digital GPIO before reading keys.
    const auto err=rtc_gpio_deinit(wakePin);
    Serial.printf("POWER WAKE EXT0 GPIO%u RTC restore=%d\n",unsigned(Board::WAKE),int(err));
  }else Serial.printf("POWER BOOT wake cause=%d\n",int(cause));
  pinMode(Board::WAKE,INPUT);
}
void begin(){state=Usb::Unknown;candidate=Usb::Unknown;stable=0;last=millis()-250;}
void update(){
  const auto now=millis();if(uint32_t(now-last)<250)return;last=now;
  const int64_t measured=readUsb();
  if(measured<0){state=Usb::Unknown;candidate=Usb::Unknown;stable=0;mv=0;return;}
  mv=static_cast<uint32_t>(measured);
  const Usb u=mv>=AppConfig::UsbPresentMv?Usb::Present:mv<=AppConfig::UsbAbsentMv?Usb::Absent:Usb::Unknown;
  if(u!=candidate){candidate=u;stable=0;state=Usb::Unknown;}
  if(stable<3)++stable;if(stable>=3)state=candidate;
}
Usb usb(){return state;}uint32_t millivolts(){return mv;}
bool usbSleepAllowed(){return AppConfig::AllowUsbSleepForTest || state==Usb::Absent;}
bool sleep(){
  // Controller calls only after idle, all keys released and settings flushed.
  if(!usbSleepAllowed() || !released() || PttControl::txOn() || PttControl::relayOn())return false;
  // Production policy checks a fresh USB reading. Bench override deliberately ignores USB detection.
  if(!AppConfig::AllowUsbSleepForTest){
    const int64_t fresh=readUsb();
    if(fresh<0 || fresh>AppConfig::UsbAbsentMv)return false;
  }
  if(!released())return false;
  PttControl::off();
  if(esp_sleep_enable_ext0_wakeup(wakePin,0)!=ESP_OK)return false;
  digitalWrite(Board::TFT_BL,LOW);
  for(auto pin:heldPins){
    if(gpio_hold_en(pin)!=ESP_OK){undoSleepPreparation();return false;}
  }
  if(!released()){undoSleepPreparation();return false;}
  gpio_deep_sleep_hold_en();
  esp_deep_sleep_start();
  undoSleepPreparation();
  return false;
}
}
