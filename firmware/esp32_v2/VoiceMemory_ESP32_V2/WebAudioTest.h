#pragma once
#include "WebAudioTestConfig.h"
#if VM_WEB_AUDIO_TEST
namespace WebAudioTest {
bool requestedAtBoot();
void begin();
void update();
}
#endif
