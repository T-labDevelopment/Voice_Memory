#pragma once
#include <Arduino.h>
namespace Worker {
enum class Stage : uint8_t { Idle, Preparing, Ready, Running, Saving, Done };
enum class Kind : uint8_t { Record, Play };
struct Status { Stage stage; uint32_t samples; bool ok; bool stopped; const char* message; };
bool begin();
bool launch(Kind kind,uint8_t slot,uint32_t seconds);
Status status();
void start();
void cancel();
void endRecord();
bool busy();
void acknowledge();
}
