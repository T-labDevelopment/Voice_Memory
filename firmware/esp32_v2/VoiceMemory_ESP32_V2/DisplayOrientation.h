#pragma once
#include <stdint.h>
namespace DisplayOrientation {
constexpr uint8_t DefaultRotation=3;
constexpr uint8_t valid(uint8_t saved){return saved==1||saved==3?saved:DefaultRotation;}
}
