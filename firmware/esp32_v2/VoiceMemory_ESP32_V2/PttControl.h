#pragma once
#include <Arduino.h>
namespace PttControl {
void begin();
void relay(bool on);
bool requestTx(bool on,bool permitted);
void off();
bool relayOn();
bool txOn();
}
