#pragma once
#include <stdint.h>
namespace DisplayOrientation {
constexpr uint8_t DefaultRotation=3;
constexpr uint8_t valid(uint8_t saved){return saved==1||saved==3?saved:DefaultRotation;}
// M4 is reserved for Web test; ambiguous combinations are ignored.
constexpr uint8_t requested(bool rec,bool m1,bool m2,bool m3,bool m4){
  return rec&&!m3&&!m4&&m1!=m2?(m1?1:3):0;
}
}
