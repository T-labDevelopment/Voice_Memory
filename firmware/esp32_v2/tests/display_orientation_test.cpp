#include "../VoiceMemory_ESP32_V2/BootControlPolicy.h"
#include "../VoiceMemory_ESP32_V2/DisplayOrientation.h"
#include <cassert>
int main(){
  using namespace BootControls;
  assert(DisplayOrientation::valid(1)==1&&DisplayOrientation::valid(3)==3&&DisplayOrientation::valid(0)==3&&DisplayOrientation::valid(255)==3);
  for(unsigned enabled=0;enabled<2;++enabled)for(unsigned mask=0;mask<256;++mask){
    const auto result=decode(mask&1,mask&2,mask&4,mask&8,mask&16,mask&32,mask&64,mask&128,enabled);
    Action expected=Action::None;
    if(mask==9||mask==10)expected=Action::Rotation1;
    if(mask==17||mask==18)expected=Action::Rotation3;
    if(enabled&&(mask==65||mask==66))expected=Action::WebAudio;
    assert(result==expected);
    assert(rotation(result)==(expected==Action::Rotation1?1:expected==Action::Rotation3?3:0));
  }
}
