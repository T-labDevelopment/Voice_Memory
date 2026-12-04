#include "Board.h"
namespace {
constexpr uint8_t pins[]={Board::REC,Board::M1,Board::M2,Board::M3,Board::M4,Board::WAKE};
constexpr uint32_t debounceMs=25;
bool candidate[6]={}, stable[6]={};
uint32_t since[6]={};
InputSnapshot snapshot{};
}
void inputsBegin() {
  for (unsigned i=0;i<6;i++) {
    pinMode(pins[i], i==5 ? INPUT : INPUT_PULLUP);
    candidate[i]=stable[i]=(digitalRead(pins[i])==LOW);
    since[i]=millis();
  }
  pinMode(Board::MIC_PTT, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(Board::AUDIO_ADC, ADC_11db);
  analogSetPinAttenuation(Board::USB_ADC, ADC_11db);
  inputsUpdate();
}
void inputsUpdate() {
  const uint32_t now=millis();
  snapshot.buttons=0;
  for (unsigned i=0;i<6;i++) {
    const bool raw=(digitalRead(pins[i])==LOW);
    if (raw!=candidate[i]) { candidate[i]=raw; since[i]=now; }
    if (uint32_t(now-since[i])>=debounceMs) stable[i]=candidate[i];
    if (stable[i]) snapshot.buttons |= uint8_t(1U<<i);
  }
  snapshot.micPtt=(digitalRead(Board::MIC_PTT)==HIGH);
}
InputSnapshot inputsSnapshot() { return snapshot; }
