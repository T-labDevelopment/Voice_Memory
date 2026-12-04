# v0.2.0-bench — 2026-12-04
Arduino IDE 2.3.11 (fixed); ESP32 Arduino core 3.3.13 (previous selection, not changed). Classic ESP32, 16MB Flash, 115200bps. No additional libraries.
Parent: 037f3b8f020e608eac78704a5958f599eaed5e55. Final hardware pin mapping unchanged. No hardware, legacy CH32, or main changes.

## Scope
- Storage.h/.cpp: dedicated internal Flash 8MiB raw partition; M1–M4, two 1MiB banks each. 4KiB header reserve per bank, 960000 byte limit (8kHz unsigned 8-bit mono, 120s). CRC32 payload/header, generation, inactive bank erase, readback, header last. Old valid bank remains available on interrupted save if unaffected. No auto-format or boot write. This design is provisional, power cut testing not yet done.
- AudioBench.h/.cpp: separate short RAM capture and DAC test (one second only, no automatic PTT or K1 exercise). Software timing pilot with late-sample abort, DC centering; not production timing or a 120s recorder. Future DMA and buffering required; ESP32 internal Flash operations may stall code.
- BenchConsole.h/.cpp: explicit serial test commands. Existing Inputs.cpp and Safety.cpp unchanged. GPIO26 and GPIO33 always OFF. Radio physically disconnected: NC still passes manual PTT.
- partitions.csv: NVS at 0x9000 (24KiB); PHY 0xf000 (4KiB); single factory app 0x10000–0x310000 (3MiB); voice 0x400000–0xC00000 (8MiB); gaps and upper 4MiB reserved. No OTA yet. Changing partition layouts or erasing all Flash may destroy previous recordings/settings. Back up data before upload. Runtime exact size, address, label/type and encryption checks gate writes.
- Initial ROM flash size reported by ESP.getFlashChipSize is not a physical capacity test.

## Bench procedure
Disconnect radio, connect USB, open sketch in Arduino IDE 2.3.11. Select ESP32 Dev Module or matching Classic board, Flash Size 16MB, compatible Custom/16MB partition option; sketch-local partitions.csv must be used (check build output). Erase All Flash Before Sketch Upload disabled unless intentionally clearing data. Verify actual partition table and compile size, then upload only to bench unit.
Serial monitor 115200, newline:
- help: commands.
- info: bank scan, empty/valid/error and generation, read-only.
- capture: 1s capture to RAM; use safe audio input, no radio. Timing errors invalidate RAM capture.
- play: DAC25 test, up to 1s, stops if MIC PTT detected; K1 stays NC, so measure DAC/analog path locally, not through rig.
- save1..save4: explicitly overwrite chosen slot with RAM sample, preserve previous valid bank during update.
- load1..load4: read into RAM (max 1s; longer recordings rejected).
- Power cycle and load again; repeat save and power-cut tests only on bench with disposable data.

## Remaining
Production record/play engines, controller, TFT, auto PTT/relay sequencing, loop timing, sleep, USB policy, exact button gestures and settings. Original T-Display (2) chat detailed decisions not recovered; avoid assuming uncertain gestures or timeouts. Recording format and limit are from Git README_JA; two-bank storage and one-second bench are implementation choices, not user-confirmed final behavior.
No Arduino toolchain present in this execution environment; compile/upload/actual timing/Flash integrity/PTT electrical behavior unverified.
References: https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/partition_table.html and prior firmware README.
