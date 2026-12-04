#pragma once
#include <Arduino.h>
#include <esp_arduino_version.h>
#if !defined(CONFIG_IDF_TARGET_ESP32)
#error "Classic ESP32 required"
#endif
#if ESP_ARDUINO_VERSION_MAJOR != 3 || ESP_ARDUINO_VERSION_MINOR != 3 || ESP_ARDUINO_VERSION_PATCH != 13
#error "Install Arduino ESP32 core 3.3.13 for this firmware baseline"
#endif
namespace Board {
constexpr uint8_t REC=13, M1=21, M2=22, M3=17, M4=27, WAKE=36;
constexpr uint8_t MIC_PTT=39, USB_ADC=38, AUDIO_ADC=32, AUDIO_DAC=25;
constexpr uint8_t RELAY=33, AUTO_PTT=26;
constexpr uint8_t TFT_BL=4, TFT_CS=5, TFT_DC=16, TFT_SCLK=18, TFT_MOSI=19, TFT_RST=23;
constexpr uint32_t FLASH_EXPECTED=16UL*1024*1024;
constexpr uint32_t SAMPLE_RATE=8000, RECORD_LIMIT_S=120;
constexpr char VERSION[]="0.4.1-integrated-pilot";
}
struct InputSnapshot { uint8_t buttons; bool micPtt; };
void safetyBegin();
void safetyHoldOff();
void inputsBegin();
void inputsUpdate();
InputSnapshot inputsSnapshot();
void diagnosticsBegin();
void diagnosticsUpdate();
