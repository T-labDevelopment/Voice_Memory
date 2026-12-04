#pragma once
#include <Arduino.h>
namespace AudioBench {
constexpr uint32_t Samples=8000;
bool capture(uint8_t* pcm,uint32_t& count);
bool play(const uint8_t* pcm,uint32_t count);
}
