#pragma once
#include <Arduino.h>
namespace AudioCapture {
enum class Result { Ok, Invalid, Unsupported, Memory, Storage, Adc, Overflow, Stopped, Timing };
bool flashSafe();
Result record(uint8_t slot,uint32_t seconds,uint32_t& saved);
const char* text(Result result);
}
