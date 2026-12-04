# v0.4.2 integrated pilot review — 2026-12-04
## Executed verification
- Host g++ (Debian 14.2.0-19) 14.2.0, -std=c++17 -Wall -Wextra -Werror: tests/policy_test.cpp PASS.
- Tested exact Git blobs (matched git hash-object): KeyGestures.h 5b4d3e59a7fc809f994787a0912e9cded9c28629, PttPolicy.h 1ad186d7b75e2c49e7f31dce38c6afe100978980, policy_test.cpp 7500ca9c550b5132f080d4d5da81091e0c9a7341.
- Covers short/long channel press, record selection, stop-key release no restart, multi-key rejection, held boot keys, millis wrap, 16 PTT permission combinations, manual/heartbeat/deadline trip conditions. Not a full controller or hardware test.
- Partition arithmetic checked: non-overlap, sector alignment, end within 16MiB, unchanged voice region, reserved 0xe000..0xffff.
- Arduino toolchain not present; network Git clone unavailable (DNS failure). No actual Arduino compile, flash or physical validation. Build-Verify.ps1 supplied but not executed here; it uses installed CLI and exact display libraries, checks generated partition table, does not upload.
## Critical correction
Earlier CSV NVS and PHY entries overlapped 0xe000..0xffff, the Arduino upload location for boot_app0.bin. NVS reduced from 0x6000 to 0x5000; remove PHY init entry, reserve 0xe000..0xffff. This is a software layout correction, not a PCB change. Factory and 8MiB voice addresses and format unchanged. Verify stock SDK uses PHY data embedded in app. Back up recordings/settings before updating any existing prototype; NVS data in the removed area may be lost; do not use merged full-flash image or erase-all when retaining recordings.
Ref: https://github.com/espressif/arduino-esp32/blob/master/platform.txt and https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/partition_table.html
## Long recording blocker
Stock Core 3.3.13 ADC ISR IRAM configuration is not verified. The maximum 120s path requires CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE enabled in the SDK itself. If absent, safe RAM-only path limits recording to 8s and may fail memory allocation. Do not simply define the macro in Arduino sketch. Espressif Library Builder can rebuild the matching SDK libraries with this Kconfig; this alternative is not built or approved in this session. Arduino IDE remains 2.3.11, no hardware change. Reference https://docs.espressif.com/projects/arduino-esp32/en/latest/lib_builder.html .
## Release gates
- Exact toolchain compile + verify partition binary; verify actual SDK flag.
- No-radio/dummy-load bench checks in V0_4_0_INTEGRATED_PILOT_JA.md, including 120s capture and playback, power-cut, timing, TFT, manual PTT, loop, sleep.
- Production auto PTT remains inhibited at boot; explicitly test on dummy load. No production release or main merge.
