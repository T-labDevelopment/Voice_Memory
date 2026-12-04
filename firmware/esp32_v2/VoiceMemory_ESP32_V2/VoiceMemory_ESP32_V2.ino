#include "Board.h"
#include "BenchConsole.h"
void setup() {
  safetyBegin();
  Serial.begin(115200);
  inputsBegin();
  diagnosticsBegin();
  benchBegin();
}
void loop() {
  safetyHoldOff();
  inputsUpdate();
  benchUpdate();
  diagnosticsUpdate();
  delay(2);
}
