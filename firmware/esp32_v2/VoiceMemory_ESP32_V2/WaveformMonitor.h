#pragma once
#include "WaveformEnvelope.h"
#include <stddef.h>
namespace WaveformMonitor {
enum class Source : uint8_t { None, Capture, Playback };
// Single producer: the existing audio worker. Never called from ADC ISR.
void begin(Source source);
void push(uint8_t sample);
void push(const uint8_t* pcm,size_t count);
// Nonblocking apart from a short protected snapshot copy; no audio buffer ownership.
bool read(Source expected,Waveform::EnvelopeFrame& frame);
}
