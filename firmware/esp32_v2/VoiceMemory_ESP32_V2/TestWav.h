#pragma once
#include <stdint.h>
namespace TestWav {
constexpr uint32_t Rate=8000;
inline void put16(uint8_t* p,uint16_t v){p[0]=uint8_t(v);p[1]=uint8_t(v>>8);}
inline void put32(uint8_t* p,uint32_t v){put16(p,uint16_t(v));put16(p+2,uint16_t(v>>16));}
inline void tag(uint8_t* p,const char* s){for(unsigned i=0;i<4;++i)p[i]=uint8_t(s[i]);}
inline void header(uint8_t (&h)[44],uint32_t n){
  tag(h,"RIFF");put32(h+4,36+2*n);tag(h+8,"WAVE");tag(h+12,"fmt ");
  put32(h+16,16);put16(h+20,1);put16(h+22,1);put32(h+24,Rate);
  put32(h+28,Rate*2);put16(h+32,2);put16(h+34,16);tag(h+36,"data");put32(h+40,2*n);
}
inline void expand(uint8_t pcm,uint8_t* p){put16(p,uint16_t((int(pcm)-128)*256));}
}
