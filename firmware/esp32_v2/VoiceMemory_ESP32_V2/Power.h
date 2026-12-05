#pragma once
#include <Arduino.h>
namespace Power {
enum class Usb : uint8_t { Unknown, Absent, Present };
void restoreAfterWake(); // before boot controls or TFT init
void begin();
void update(); // idle only, never while ADC DMA is owned by Worker
Usb usb();
uint32_t millivolts();
bool usbSleepAllowed(); // common policy for request, wait and final entry
bool sleep();
}
