#pragma once
#include <Arduino.h>
#include "AudioHooks.h"
namespace AudioPlayback {
enum class Result { Ok, Storage, Dac, Stopped };
Result play(uint8_t slot,uint32_t& queued,const AudioHooks* hooks=nullptr);
const char* text(Result result);
}
