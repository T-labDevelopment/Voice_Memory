#pragma once
#include <stdint.h>
namespace BootControls {
enum class Action:uint8_t { None, Rotation1, Rotation3, WebAudio };
// Exactly one module button and exactly one designated channel;
// REC is never a modifier. Reject REC/M3/WAKE and ambiguous chords.
constexpr Action decode(bool btn35,bool btn0,bool rec,bool m1,bool m2,bool m3,bool m4,bool wake,bool webEnabled){
  return (btn35==btn0||rec||m3||wake)?Action::None:
    (m1&&!m2&&!m4)?Action::Rotation1:
    (m2&&!m1&&!m4)?Action::Rotation3:
    (webEnabled&&m4&&!m1&&!m2)?Action::WebAudio:Action::None;
}
constexpr uint8_t rotation(Action a){
  return a==Action::Rotation1?1:a==Action::Rotation3?3:0;
}
}
