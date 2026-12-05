# v0.4.11-power-hold-pilot — 2026-12-05 JST
Parent 7498253526b4b582a1cb4737524327fb850f63d8. User request: enable power sleep operation by 3-second hold.
## Operation
In IDLE, hold the external Power button (GPIO36) alone for at least 3000ms after debounce. Short presses do not sleep. At threshold check USB and mic PTT as before; if allowed show RELEASE SLEEP KEY. Enter Deep Sleep only after key release and existing final safety checks. Other operation buttons interrupt the hold; REC/M1-M4 in SleepWait cancel the pending sleep. Holding Power from recording/playback cannot arm a later sleep: a fresh idle press is required. Existing active-operation short-press stop/cancel, saving protection, USB prohibition, wake by Power press (EXT0, no 3s wake requirement), PTT/relay/backlight holds, display and recording format retained. No auto sleep.
## Implementation
AppConfig::PowerHoldMs=3000, separate PowerGesture.h, Controller.cpp uses nonblocking elapsed time and one-shot threshold. No changes to Power.cpp. Test source tests/power_gesture_test.cpp covers early release, boundary, one-shot, busy-to-idle, interruption and millis wrap. Test source added; actual C++/Arduino build and device test not run here.
## Check
USB disconnected and independent power: press 1–2s and release (remain IDLE); press >=3s (RELEASE SLEEP KEY), release (sleep); short press wakes. USB attached, PTT active, or recording save must not enter sleep. Verify current consumption and data retention as in v0.4.10.
