#include "../VoiceMemory_ESP32_V2/RecordChord.h"
#include <cassert>
int main(){
  using namespace RecordChord;
  assert(evaluate(1,1,false).action==Action::Select);
  assert(evaluate(1,0,true).action==Action::Select);
  assert(evaluate(0,0,true).action==Action::Cancel);
  for(unsigned i=0;i<4;++i){
    uint8_t m=2U<<i;
    auto e=evaluate(1|m,m,true);assert(e.action==Action::Record&&e.slot==i);
    e=evaluate(1|m,1|m,false);assert(e.action==Action::Record&&e.slot==i);
    assert(evaluate(1|m,1,false).action==Action::Cancel);
    assert(evaluate(m,m,false).action==Action::None);
    assert(evaluate(m,m,true).action==Action::Cancel);
  }
  assert(evaluate(7,6,true).action==Action::Cancel);
  assert(evaluate(35,34,true).action==Action::Cancel);
  assert(evaluate(3,0,false).action==Action::None);
}
