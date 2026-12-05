#include "BootControls.h"
#include "Board.h"
namespace BootControls {
namespace {
constexpr uint32_t WindowMs=2000,DebounceMs=40;
bool pressed(uint8_t pin){return digitalRead(pin)==LOW;}
Action sample(bool webEnabled){
  return decode(pressed(Board::MODULE_BTN35),pressed(Board::MODULE_BTN0),
    pressed(Board::REC),pressed(Board::M1),pressed(Board::M2),pressed(Board::M3),
    pressed(Board::M4),pressed(Board::WAKE),webEnabled);
}
}
Action choose(bool webEnabled){
  pinMode(Board::MODULE_BTN35,INPUT); // board external pull-up, ESP32 GPIO35 input-only
  pinMode(Board::MODULE_BTN0,INPUT_PULLUP); // after ROM boot only
  const uint8_t keys[]={Board::REC,Board::M1,Board::M2,Board::M3,Board::M4};
  for(auto key:keys)pinMode(key,INPUT_PULLUP);
  pinMode(Board::WAKE,INPUT); // board external pull-up
  Serial.println("BOOT SERVICE: GPIO35 at power-on, GPIO0 after reset only; + M1/M2/M4");
  const uint32_t start=millis();
  uint32_t changed=start;
  Action candidate=Action::None;
  while(uint32_t(millis()-start)<WindowMs){
    const auto current=sample(webEnabled);
    const uint32_t now=millis();
    if(current!=candidate){candidate=current;changed=now;}
    if(candidate!=Action::None&&uint32_t(now-changed)>=DebounceMs){
      Serial.printf("BOOT SERVICE action=%u\n",unsigned(candidate));
      return candidate;
    }
    delay(5);
  }
  return Action::None;
}
}
