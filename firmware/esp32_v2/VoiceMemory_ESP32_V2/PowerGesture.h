#pragma once
#include <stdint.h>
namespace PowerGesture {
class Hold {
  bool armed=false;
  uint32_t since=0;
public:
  // Require a fresh press in idle. A hold started during another operation
  // cannot turn into a sleep request when that operation finishes.
  bool update(uint32_t now,bool onlyPower,bool eligible,bool rising,uint32_t duration){
    if(!onlyPower||!eligible){armed=false;return false;}
    if(rising){armed=true;since=now;}
    if(armed&&uint32_t(now-since)>=duration){armed=false;return true;}
    return false;
  }
};
}
