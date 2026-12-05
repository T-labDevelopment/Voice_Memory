#pragma once
#include "BootControlPolicy.h"
namespace BootControls {
// Call only after the ESP32 firmware has started; never hold GPIO0 during reset.
Action choose(bool webEnabled);
}
