#pragma once
#include <Arduino.h>
namespace Settings {
void begin();
uint32_t gap();
uint8_t slot();
bool setGap(uint32_t ms);
void setSlot(uint8_t s);
bool flush();
}
