#pragma once
#include <stdint.h>
namespace PttPolicy {
constexpr bool allow(bool permit,bool relay,bool mic,bool monitor){return permit&&relay&&!mic&&monitor;}
constexpr bool trip(bool mic,int64_t now,int64_t beat,int64_t start,int64_t heartbeatUs,int64_t maximumUs){
  return mic||now-beat>=heartbeatUs||now-start>=maximumUs;
}
}
