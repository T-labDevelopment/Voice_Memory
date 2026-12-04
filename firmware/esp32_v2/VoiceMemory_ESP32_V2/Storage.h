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
// Serialized stream API. Caller must not invoke other storage operations concurrently.
struct Writer { uint32_t position=0,limit=0,count=0,crcState=0xffffffffUL,generation=0; uint8_t slot=0; bool open=false; };
struct Reader { uint32_t position=0,count=0,cursor=0; bool open=false; };
bool prepare(Writer& w,uint8_t slot,uint32_t maxSamples,bool (*cancelled)()=nullptr);
bool append(Writer& w,const uint8_t* src,size_t count);
bool finish(Writer& w);
void abort(Writer& w);
bool openRead(Reader& r,uint8_t slot);
bool read(Reader& r,uint8_t* dst,size_t capacity,size_t& count);
void closeRead(Reader& r);
}
