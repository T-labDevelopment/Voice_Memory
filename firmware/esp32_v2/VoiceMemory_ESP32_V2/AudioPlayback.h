#pragma once
#include <Arduino.h>
namespace AudioPlayback {
enum class Result { Ok, Storage, Dac, Stopped };
Result play(uint8_t slot,uint32_t& queued);
const char* text(Result result);
}
