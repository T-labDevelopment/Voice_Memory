#include "Board.h"
#include "AppConfig.h"
#include "Controller.h"
#include "Display.h"
#include "BootControls.h"
#include "Power.h"
#include "Service.h"
#include "BenchConsole.h"
#include "WebAudioTest.h"
#if VM_WEB_AUDIO_TEST
namespace {bool webAudioMode=false;}
#endif
void setup(){
  safetyBegin();Serial.begin(115200);Serial.printf("\nVoiceMemory %s\n",Board::VERSION);
  Serial.printf("Arduino ESP32 Core %d.%d.%d (recommended 4.0.0)\n",
    ESP_ARDUINO_VERSION_MAJOR,ESP_ARDUINO_VERSION_MINOR,ESP_ARDUINO_VERSION_PATCH);
  Power::restoreAfterWake();
  const auto bootAction=AppConfig::LegacyBench?BootControls::Action::None:
    BootControls::choose(VM_WEB_AUDIO_TEST!=0);
  if(!AppConfig::LegacyBench)Display::configureOrientationAtBoot(BootControls::rotation(bootAction));
#if VM_WEB_AUDIO_TEST
  if(!AppConfig::LegacyBench && bootAction==BootControls::Action::WebAudio){
    webAudioMode=true;WebAudioTest::begin();return;
  }
#endif
  if(AppConfig::LegacyBench){inputsBegin();diagnosticsBegin();benchBegin();}
  else{Controller::begin();serviceBegin();}
}
void loop(){
#if VM_WEB_AUDIO_TEST
  if(webAudioMode){WebAudioTest::update();delay(1);return;}
#endif
  if(AppConfig::LegacyBench){safetyHoldOff();inputsUpdate();benchUpdate();diagnosticsUpdate();}
  else{Controller::update();serviceUpdate();}
  delay(1);
}
