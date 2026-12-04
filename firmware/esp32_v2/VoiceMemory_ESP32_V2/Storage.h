#pragma once
#include <Arduino.h>
namespace VoiceStorage {
constexpr uint32_t BankBytes=0x100000, HeaderBytes=0x1000, RegionBytes=8*BankBytes;
constexpr uint32_t MaxSamples=8000UL*120;
constexpr uint8_t Slots=4;
static_assert(MaxSamples<=BankBytes-HeaderBytes,"bank too small");
struct Info { uint32_t samples; uint32_t generation; bool valid; };
bool begin();
bool ready();
// slot 0..3. No automatic formatting or writes on boot.
bool info(uint8_t slot,Info& out);
bool load(uint8_t slot,uint8_t* dst,size_t capacity,uint32_t& count);
bool save(uint8_t slot,const uint8_t* src,uint32_t count);
}
