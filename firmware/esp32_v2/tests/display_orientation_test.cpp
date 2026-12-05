#include "../VoiceMemory_ESP32_V2/DisplayOrientation.h"
#include <cassert>
int main(){
  using namespace DisplayOrientation;
  assert(valid(1)==1&&valid(3)==3&&valid(0)==3&&valid(255)==3);
  for(unsigned mask=0;mask<32;++mask){
    const auto actual=requested(mask&1,mask&2,mask&4,mask&8,mask&16);
    assert(actual==(mask==3?1:mask==5?3:0));
  }
}
