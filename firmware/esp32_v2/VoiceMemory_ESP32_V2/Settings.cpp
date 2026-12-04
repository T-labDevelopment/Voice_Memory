#include "Settings.h"
#include "AppConfig.h"
#include <Preferences.h>
namespace Settings {
namespace {Preferences prefs; bool opened=false,dirty=false; uint32_t gapMs=AppConfig::LoopGapDefaultMs;uint8_t selected=0;}
void begin(){
  opened=prefs.begin("voicecfg",false);
  if(!opened) return;
  const auto g=prefs.getUInt("gap",gapMs); if(g>=AppConfig::LoopGapMinMs&&g<=AppConfig::LoopGapMaxMs)gapMs=g;
  const auto s=prefs.getUChar("slot",0);if(s<4)selected=s;
}
uint32_t gap(){return gapMs;} uint8_t slot(){return selected;}
bool setGap(uint32_t ms){if(ms<AppConfig::LoopGapMinMs||ms>AppConfig::LoopGapMaxMs)return false;dirty|=gapMs!=ms;gapMs=ms;return true;}
void setSlot(uint8_t s){if(s<4){dirty|=selected!=s;selected=s;}}
bool flush(){
  if(!dirty)return true;
  if(!opened)return false;
  if(prefs.putUInt("gap",gapMs)!=sizeof(uint32_t)||prefs.putUChar("slot",selected)!=sizeof(uint8_t))return false;
  dirty=false;return true;
}
}
