#pragma once
#include <stdint.h>
namespace Waveform {
constexpr uint8_t Bins=80, SamplesPerBin=20, PublishBins=20;
struct EnvelopeFrame {
  uint8_t lo[Bins]{},hi[Bins]{};
  uint8_t count=0;
  uint8_t peak=0; // absolute distance from unsigned PCM midpoint (0..128)
};
class Envelope {
  uint8_t lo[Bins]{},hi[Bins]{};
  uint8_t next=0,count=0,used=0,low=255,high=0,sincePublish=0;
public:
  void clear(){next=count=used=sincePublish=0;low=255;high=0;}
  // One min/max bin per 20 PCM samples; publish first bin, then every 20 bins.
  bool push(uint8_t pcm){
    if(pcm<low)low=pcm;
    if(pcm>high)high=pcm;
    if(++used<SamplesPerBin)return false;
    lo[next]=low;hi[next]=high;
    if(++next==Bins)next=0;
    if(count<Bins)++count;
    used=0;low=255;high=0;
    if(count==1 || ++sincePublish>=PublishBins){sincePublish=0;return true;}
    return false;
  }
  EnvelopeFrame snapshot()const{
    EnvelopeFrame f{};f.count=count;
    const unsigned oldest=(unsigned(next)+Bins-count)%Bins;
    for(unsigned i=0;i<count;++i){
      const unsigned j=(oldest+i)%Bins,k=Bins-count+i;
      f.lo[k]=lo[j];f.hi[k]=hi[j];
      const int a=128-int(lo[j]),b=int(hi[j])-128;
      if(a>f.peak)f.peak=uint8_t(a);
      if(b>f.peak)f.peak=uint8_t(b);
    }
    return f;
  }
};
}
