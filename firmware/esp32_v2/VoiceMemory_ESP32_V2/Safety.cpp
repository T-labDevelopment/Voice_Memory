#include "Board.h"
// Diagnostic build never enables either output.
void safetyBegin() {
  digitalWrite(Board::AUTO_PTT, LOW);
  pinMode(Board::AUTO_PTT, OUTPUT);
  digitalWrite(Board::AUTO_PTT, LOW);
  digitalWrite(Board::RELAY, LOW);
  pinMode(Board::RELAY, OUTPUT);
  digitalWrite(Board::RELAY, LOW);
}
void safetyHoldOff() {
  digitalWrite(Board::AUTO_PTT, LOW);
  digitalWrite(Board::RELAY, LOW);
}
