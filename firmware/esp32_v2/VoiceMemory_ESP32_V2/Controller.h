#pragma once
#include <Arduino.h>
namespace Controller {
bool begin();
void update();
bool idle();
bool txEnable(bool on);
void stop();
void status();
}
