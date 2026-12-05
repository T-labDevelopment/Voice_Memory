#pragma once
#include <stdint.h>
namespace AppConfig {
// Commissioning defaults. Do not enable on a real transmitter before bench validation.
constexpr bool TxEnabledAtBoot=false;
constexpr bool LegacyBench=false;
constexpr bool AllowUsbSleepForTest=true; // temporary: permit sleep on USB power, including unknown ADC state
constexpr uint32_t RelaySettleMs=50, RelayReleaseMs=40, TxLeadMs=120;
constexpr uint32_t LoopGapDefaultMs=5000, LoopGapMinMs=1000, LoopGapMaxMs=60000;
constexpr uint32_t PowerHoldMs=3000; // sleep request, not wake or stop
constexpr uint32_t LongPressMs=700, ArmTimeoutMs=60000, PrepTimeoutMs=45000;
constexpr uint32_t TxMaxMs=122000, MicReleaseDebounceMs=20;
constexpr uint32_t UsbPresentMv=1800, UsbAbsentMv=1000;
constexpr uint32_t IdleSleepMs=0; // disabled: only physical SLEEP request in pilot
}
