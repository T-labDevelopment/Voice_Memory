#pragma once
#include <stdint.h>
namespace KeyGestures {
enum class Mode : uint8_t { Idle, Select, Active, Ignore };
enum class Action : uint8_t { None, Play, Record, Stop };
struct Event { Action action=Action::None;uint8_t slot=0;bool loop=false; };
class Channels {
  uint8_t previous=0, armed=0; Mode origin=Mode::Ignore;uint32_t since=0;
public:
  void reset(uint8_t mask=0){previous=mask&15U;armed=0;origin=Mode::Ignore;}
  Event update(uint8_t mask,Mode mode,uint32_t now,uint32_t longMs){
    mask&=15U;const uint8_t rise=mask&~previous,fall=previous&~mask;previous=mask;
    if(mode==Mode::Active){armed=0;return {rise?Action::Stop:Action::None,0,false};}
    if(mode==Mode::Ignore){armed=0;return {};}
    if(armed && mode!=origin)armed=0;
    if(mask && (mask&(mask-1U))){armed=0;return {};}
    if(rise){armed=mask;origin=mode;since=now;}
    if(armed&&(fall&armed)&&!mask){
      uint8_t s=0;while(!(armed&(1U<<s)))++s;armed=0;
      return {mode==Mode::Select?Action::Record:Action::Play,s,mode==Mode::Idle&&uint32_t(now-since)>=longMs};
    }
    return {};
  }
};
}
