#pragma once
#include <stdint.h>
namespace RecordChord {
constexpr uint8_t Rec=1, Channels=30, Power=32;
enum class Action:uint8_t { None, Select, Cancel, Record };
struct Event { Action action; uint8_t slot; };
inline Event evaluate(uint8_t mask,uint8_t rise,bool selecting){
  const uint8_t channels=mask&Channels;
  if(!(mask&Rec))return {selecting?Action::Cancel:Action::None,0};
  if(!selecting&&!(rise&Rec))return {Action::None,0};
  if((mask&Power)||(channels&&(channels&(channels-1U)))||
     (channels&&!(rise&channels)))return {Action::Cancel,0};
  if(!channels)return {Action::Select,0};
  uint8_t slot=0;
  while(!(channels&(2U<<slot)))++slot;
  return {Action::Record,slot};
}
}
