#include "../VoiceMemory_ESP32_V2/PowerGesture.h"
#include <cassert>
int main(){
  PowerGesture::Hold h;
  auto u=[&](uint32_t t,bool down,bool idle,bool edge){return h.update(t,down,idle,edge,3000);};
  assert(!u(100,true,true,true));assert(!u(3099,true,true,false));
  assert(!u(3099,false,true,false));assert(!u(5000,false,true,false));
  assert(!u(6000,true,true,true));assert(!u(8999,true,true,false));
  assert(u(9000,true,true,false));assert(!u(12000,true,true,false));
  assert(!u(13000,false,true,false));
  assert(!u(14000,true,false,true));assert(!u(18000,true,true,false));
  assert(!u(19000,false,true,false));
  assert(!u(20000,true,true,true));assert(!u(21000,false,true,false));
  assert(!u(24000,true,true,false));
  assert(!u(25000,false,true,false));
  assert(!u(0xfffffff0U,true,true,true));
  assert(!u(uint32_t(0xfffffff0U+2999U),true,true,false));
  assert(u(uint32_t(0xfffffff0U+3000U),true,true,false));
}
