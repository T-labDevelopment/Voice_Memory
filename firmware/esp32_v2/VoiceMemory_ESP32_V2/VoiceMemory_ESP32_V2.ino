#include "Board.h"
#include "AppConfig.h"
#include "Controller.h"
#include "Service.h"
#include "BenchConsole.h"
void setup(){
  safetyBegin();Serial.begin(115200);Serial.printf("\nVoiceMemory %s\n",Board::VERSION);
  if(AppConfig::LegacyBench){inputsBegin();diagnosticsBegin();benchBegin();}
  else{Controller::begin();serviceBegin();}
}
void loop(){
  if(AppConfig::LegacyBench){safetyHoldOff();inputsUpdate();benchUpdate();diagnosticsUpdate();}
  else{Controller::update();serviceUpdate();}
  delay(1);
}
