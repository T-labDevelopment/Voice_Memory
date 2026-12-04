#include "Board.h"
namespace {
uint32_t lastReport=0;
uint8_t lastButtons=0xff;
bool lastPtt=false;
}
void diagnosticsBegin() {
  const uint32_t capacity=ESP.getFlashChipSize();
  Serial.printf("\nVoiceMemory ESP32 V2 %s\n",Board::VERSION);
  Serial.printf("Core %d.%d.%d\n",ESP_ARDUINO_VERSION_MAJOR,ESP_ARDUINO_VERSION_MINOR,ESP_ARDUINO_VERSION_PATCH);
  Serial.printf("FLASH reported=%lu expected=%lu match=%s\n",
    (unsigned long)capacity,(unsigned long)Board::FLASH_EXPECTED,
    capacity==Board::FLASH_EXPECTED ? "YES" : "NO");
  Serial.println("DIAG ONLY: AUTO_PTT=OFF, RELAY=OFF; no erase, record, playback or sleep");
}
void diagnosticsUpdate() {
  const InputSnapshot s=inputsSnapshot();
  const uint32_t now=millis();
  if (s.buttons==lastButtons && s.micPtt==lastPtt && uint32_t(now-lastReport)<500) return;
  lastReport=now; lastButtons=s.buttons; lastPtt=s.micPtt;
  Serial.printf("REC=%u M1=%u M2=%u M3=%u M4=%u WAKE=%u MIC_PTT=%u AUDIO_RAW=%u USB_RAW=%u\n",
    unsigned((s.buttons>>0)&1),unsigned((s.buttons>>1)&1),unsigned((s.buttons>>2)&1),
    unsigned((s.buttons>>3)&1),unsigned((s.buttons>>4)&1),unsigned((s.buttons>>5)&1),
    unsigned(s.micPtt),unsigned(analogRead(Board::AUDIO_ADC)),unsigned(analogRead(Board::USB_ADC)));
}
