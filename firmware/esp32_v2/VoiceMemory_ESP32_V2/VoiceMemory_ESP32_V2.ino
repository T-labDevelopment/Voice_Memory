#include "Board.h"
void setup() {
  safetyBegin();
  Serial.begin(115200);
  inputsBegin();
  diagnosticsBegin();
}
void loop() {
  safetyHoldOff();
  inputsUpdate();
  diagnosticsUpdate();
  delay(2);
}
