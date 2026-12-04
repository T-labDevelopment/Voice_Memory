#include "WaveformMonitor.h"
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
namespace WaveformMonitor {
namespace {
Waveform::Envelope envelope;
Source producer=Source::None, publishedSource=Source::None;
Waveform::EnvelopeFrame published{};
uint32_t publishedAt=0;
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
}
void begin(Source source){
  envelope.clear();producer=source;
  portENTER_CRITICAL(&mux);
  published=Waveform::EnvelopeFrame{};publishedSource=source;publishedAt=millis();
  portEXIT_CRITICAL(&mux);
}
void push(uint8_t sample){
  if(!envelope.push(sample))return;
  const auto frame=envelope.snapshot();const uint32_t now=millis();
  portENTER_CRITICAL(&mux);
  published=frame;publishedSource=producer;publishedAt=now;
  portEXIT_CRITICAL(&mux);
}
void push(const uint8_t* pcm,size_t count){for(size_t i=0;i<count;++i)push(pcm[i]);}
bool read(Source expected,Waveform::EnvelopeFrame& frame){
  uint32_t at;Source source;
  portENTER_CRITICAL(&mux);
  frame=published;at=publishedAt;source=publishedSource;
  portEXIT_CRITICAL(&mux);
  return source==expected&&frame.count&&uint32_t(millis()-at)<=500;
}
}
