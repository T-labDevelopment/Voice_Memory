#include "Board.h"
#include "PttControl.h"
namespace PttControl {
namespace {bool relayState=false,txState=false;}
void begin(){safetyBegin(); relayState=false;txState=false;}
void relay(bool on){
  if(!on) requestTx(false,false);
  digitalWrite(Board::RELAY,on?HIGH:LOW); relayState=on;
}
bool requestTx(bool on,bool permitted) {
  const bool allowed=on && permitted && relayState && digitalRead(Board::MIC_PTT)==LOW;
  digitalWrite(Board::AUTO_PTT,allowed?HIGH:LOW); txState=allowed;
  return !on || allowed;
}
void off(){requestTx(false,false);relay(false);}
bool relayOn(){return relayState;}
bool txOn(){return txState;}
}
