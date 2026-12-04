#include "../VoiceMemory_ESP32_V2/WaveformEnvelope.h"
#include <cassert>
#include <cstdio>
int main(){
  using namespace Waveform;
  Envelope e;
  assert(e.snapshot().count==0);
  for(unsigned i=0;i<SamplesPerBin-1;++i)assert(!e.push(128));
  assert(e.push(128));
  auto f=e.snapshot();assert(f.count==1&&f.peak==0&&f.lo[79]==128&&f.hi[79]==128);
  for(unsigned i=0;i<SamplesPerBin;++i)e.push(i%2?255:0);
  f=e.snapshot();assert(f.count==2&&f.peak==128&&f.lo[78]==128&&f.hi[78]==128&&f.lo[79]==0&&f.hi[79]==255);
  e.clear();
  for(unsigned k=0;k<100;++k)for(unsigned j=0;j<SamplesPerBin;++j)e.push(uint8_t(k));
  f=e.snapshot();assert(f.count==80&&f.lo[0]==20&&f.hi[79]==99&&f.peak==108);
  e.clear();assert(e.snapshot().count==0);
  unsigned publishes=0;
  for(unsigned i=0;i<8000;++i)if(e.push(128))++publishes;
  assert(publishes==20&&e.snapshot().peak==0);
  puts("PASS: waveform envelope, ring order, silence, peak, publish cadence");
}
