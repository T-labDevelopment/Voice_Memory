#include "Power.h"
#include "Board.h"
#include "AppConfig.h"
#include "PttControl.h"
#include <esp_sleep.h>
#include <driver/gpio.h>
namespace Power {
namespace {Usb state=Usb::Unknown,candidate=Usb::Unknown;uint8_t stable=0;uint32_t last=0,mv=0;}
void begin(){state=Usb::Unknown;candidate=Usb::Unknown;stable=0;last=millis()-250;}
void update(){
  const auto now=millis();if(uint32_t(now-last)<250)return;last=now;
  analogReadResolution(12);analogSetPinAttenuation(Board::USB_ADC,ADC_11db);
  // Core 3.x returns unsigned millivolts, 4.x returns signed millivolts.
  const auto reading=analogReadMilliVolts(Board::USB_ADC);
  const int64_t measured=static_cast<int64_t>(reading);
  if(measured<0){state=Usb::Unknown;candidate=Usb::Unknown;stable=0;mv=0;return;}
  mv=static_cast<uint32_t>(measured);
  const Usb u=mv>=AppConfig::UsbPresentMv?Usb::Present:mv<=AppConfig::UsbAbsentMv?Usb::Absent:Usb::Unknown;
  if(u!=candidate){candidate=u;stable=0;state=Usb::Unknown;}
  if(stable<3)++stable;if(stable>=3)state=candidate;
}
Usb usb(){return state;}uint32_t millivolts(){return mv;}
bool sleep(){
  if(state!=Usb::Absent || digitalRead(Board::WAKE)==LOW || digitalRead(Board::MIC_PTT)==HIGH)return false;
  PttControl::off();
  if(esp_sleep_enable_ext0_wakeup(GPIO_NUM_36,0)!=ESP_OK)return false;
  digitalWrite(Board::TFT_BL,LOW);esp_deep_sleep_start();return false;
}
}
