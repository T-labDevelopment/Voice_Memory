#include "../VoiceMemory_ESP32_V2/KeyGestures.h"
#include "../VoiceMemory_ESP32_V2/PttPolicy.h"
#include <cassert>
#include <cstdio>
using namespace KeyGestures;
int main(){
  Channels k;
  assert(k.update(1,Mode::Idle,0,700).action==Action::None);
  auto e=k.update(0,Mode::Idle,100,700);assert(e.action==Action::Play&&e.slot==0&&!e.loop);
  k.update(8,Mode::Idle,200,700);e=k.update(0,Mode::Idle,900,700);assert(e.action==Action::Play&&e.slot==3&&e.loop);
  k.update(4,Mode::Select,1000,700);e=k.update(0,Mode::Select,1800,700);assert(e.action==Action::Record&&e.slot==2&&!e.loop);
  assert(k.update(2,Mode::Active,2000,700).action==Action::Stop);
  assert(k.update(0,Mode::Idle,2100,700).action==Action::None);
  k.update(1,Mode::Idle,2200,700);k.update(3,Mode::Idle,2250,700);k.update(2,Mode::Idle,2300,700);
  assert(k.update(0,Mode::Idle,2350,700).action==Action::None);
  k.reset(4);assert(k.update(0,Mode::Idle,2400,700).action==Action::None);
  k.update(1,Mode::Idle,0xffffff00U,700);assert(k.update(0,Mode::Idle,0x300U,700).loop);
  for(int permit=0;permit<2;++permit)for(int relay=0;relay<2;++relay)for(int mic=0;mic<2;++mic)for(int mon=0;mon<2;++mon)
    assert(PttPolicy::allow(permit,relay,mic,mon)==bool(permit&&relay&&!mic&&mon));
  assert(!PttPolicy::trip(false,99000,0,0,100000,122000000));
  assert(PttPolicy::trip(false,100000,0,0,100000,122000000));
  assert(PttPolicy::trip(true,1,0,0,100000,122000000));
  assert(PttPolicy::trip(false,122000000,122000000,0,100000,122000000));
  puts("PASS: key gestures and PTT policy");
}
