#include "Board.h"
#include "AppConfig.h"
#include "Controller.h"
#include "Service.h"
#include "BenchConsole.h"
void setup(){
  safetyBegin();Serial.begin(115200);Serial.printf("\nVoiceMemory %s\n",Board::VERSION);
  Serial.printf("Arduino ESP32 Core %d.%d.%d (recommended 4.0.0)\n",
    ESP_ARDUINO_VERSION_MAJOR,ESP_ARDUINO_VERSION_MINOR,ESP_ARDUINO_VERSION_PATCH);
  if(AppConfig::LegacyBench){inputsBegin();diagnosticsBegin();benchBegin();}
  else{Controller::begin();serviceBegin();}
}
void loop(){
  if(AppConfig::LegacyBench){safetyHoldOff();inputsUpdate();benchUpdate();diagnosticsUpdate();}
  else{Controller::update();serviceUpdate();}
  delay(1);
}
