#pragma once
#include <Arduino.h>
namespace Display {
struct Frame {
  char state[20];char note[32];uint8_t slot;uint32_t samples,limit;
  bool loop,tx,relay,mic,txAllowed,usb,usbKnown;
};
bool begin();
void post(const Frame& frame);
}
