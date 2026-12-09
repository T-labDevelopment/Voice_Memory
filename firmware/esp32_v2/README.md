# VoiceMemory ESP32 V2 — Arduino firmware
2026-12-04 / v0.1.0-diagnostic
## Development environment
Arduino IDE **2.3.11** (user-fixed), Espressif Arduino core **3.3.13** (initial selection), Classic ESP32 T-Display, 16MB Flash, serial 115200. No additional libraries in diagnostic stage. Do not use S3. Open VoiceMemory_ESP32_V2/VoiceMemory_ESP32_V2.ino. Compile and confirm board and Flash settings before uploading. No custom partition yet. Actual compile/upload unverified.
Official releases: https://github.com/arduino/arduino-ide/releases/tag/2.3.11 and https://github.com/espressif/arduino-esp32/releases/tag/3.3.13
## Hardware baseline
c38ac5d808fb84ec0fbdc667f2e42a59ea5824c3; hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pcb (blob 3e891bb5bf7efb5a8f9664a1bf6ef3317fd75901). Final PCB pad nets compared with preorder_pin_verified_2026-11-24/MODULE_PINMAP_AUDIT_2026-11-24.csv. Earlier draft pinmap is obsolete: external SPI pins became M1–M4 inputs. Use internal flash. No hardware or legacy CH32 changes.
## Diagnostic stage
Safety.cpp keeps GPIO26/33 LOW; Inputs.cpp debounces six active-low keys and reads GPIO39 active-high PTT; Diagnostics.cpp prints raw ADC32/38 and reported flash capacity. Board.h holds pin constants. No relay exercise, DAC output, screen, flash writes or sleep. Do not attach a radio for initial testing; NC relay still passes manual PTT through. Verify GPIO levels during boot with instruments. Reported flash size is not a full capacity test. Boot/reset electrical safety is not guaranteed by software alone.
## Planned modules (not implemented)
- Display: onboard ST7789, independently updated UI; all status indicators on TFT.
- Storage: dedicated internal flash data partition, no overlap with app/NVS; verify actual size and partition map before write. Four slots; 8 kHz / 8 bit mono, max 120 s per slot per earlier functional spec; 3,840,000 bytes payload total. Atomic metadata and interrupted recording handling.
- AudioCapture / AudioPlayback: ADC1 GPIO32, DAC1 GPIO25, timed sampling and buffered audio.
- PttControl: relay GPIO33, auto PTT GPIO26, manual priority GPIO39, release before relay restoration; no transmit before safe state.
- Controller: idle, record-arm, recording, save, playback, loop wait, fault; record only during mic PTT; loop gaps with auto PTT off. Exact button gestures and gap duration pending confirmation from earlier specification.
- Power: USB ADC38, sleep/wake GPIO36 external pullup; turn off PTT/relay and TFT before sleep; validate power circuitry first.
- Settings: persistent preferences separate from recordings.
- Diagnostics: USB serial and fault records.
## Unresolved
Full prior chat specification could not be recovered; final PCB and Git docs take precedence. Exact UI gestures, sleep timing, loop interval, ADC thresholds, storage partition, mic bias, actual board variant, boot PTT levels and library version for TFT require verification. No radio connection until dummy load / bench testing. No main merge.

## v0.2.0-bench
See [bench scope and test procedure](V0_2_0_BENCH_JA.md). The v0.1.0 description above is historical. v0.2.0 adds separate storage and audio bench modules, custom partition and explicit serial commands; no PTT/relay exercise. Arduino IDE 2.3.11 fixed.

## v0.3.0-audio-engine
See [連続録再エンジン検証仕様](V0_3_0_AUDIO_ENGINE_JA.md). v0.2.0 historical; PTT and relay still disabled. Streaming 120s is gated by SDK IRAM support; RAM fallback max 8s. Build and bench verification pending.

## v0.4.0-integrated-pilot
[Integrated pilot operating instructions and verification](V0_4_0_INTEGRATED_PILOT_JA.md). All feature modules have an initial implementation; TX inhibit at boot, exact build and hardware tests pending. Standard SDK may limit recording to 8 seconds. Earlier descriptions are historical.

## Current: v0.4.2 integrated pilot
[Verification status and remaining gates](V0_4_2_VERIFICATION_JA.md), [operating and bench instructions](V0_4_0_INTEGRATED_PILOT_JA.md), [compile-only helper](Build-Verify.ps1). All requested functional areas have pilot code, not a verified production release. Host policy tests PASS; Arduino compile and hardware tests pending. Arduino IDE 2.3.11 / core 3.3.13 unchanged. The corrected partitions.csv reserves boot_app0 space; recording bank addresses unchanged.

## v0.4.3-splash-pilot
[Startup logo and bench test notes](V0_4_3_SPLASH_JA.md). Compile / physical validation pending. Earlier version descriptions are historical.

## Fixed Arduino library dependencies
[ライブラリ管理情報・導入手順](LIBRARIES_JA.md) / [依存バージョン・ZIP SHA-256](libraries.lock.json). All three uploaded ZIPs passed archive CRC and library.properties version checks on 2026-12-04. Firmware code unchanged; actual installation and compile remain pending.

## v0.4.4-core-flex-pilot
Arduino IDE 2.3.11, recommended stable ESP32 Core 4.0.0; version equality guard removed, Classic ESP32 target guard retained. 3.3.x and 4.x are compatibility test targets, not verified builds. See [current environment and change notes](V0_4_4_CORE_FLEX_JA.md). Previous version-specific environment instructions are historical. Library recommendations and recording layout unchanged.

## v0.4.5-display-rotate-pilot
[初回実機書き込み報告・表示方向修正](V0_4_5_DISPLAY_ROTATION_JA.md). User-reported first successful flash and visible idle UI. TFT rotation 1 -> 3; all other behavior retained. Exact previously flashed source/core and new build/rotation remain unverified. Dependency lock describes the unchanged v0.4.4 baseline.

## v0.4.6-waveform-pilot
[波形モニタ仕様](V0_4_6_WAVEFORM_JA.md). Real PCM envelope during REC/PLAY, no analog feedback. Build/bench pending. All prior GPIO, recording format and dependency recommendations remain.

## v0.4.7-web-audio-test
[一時的なWeb音声試聴モード](V0_4_7_WEB_AUDIO_TEST_JA.md). REC+M4 at boot, read-only saved WAV, normal mode Wi-Fi off. Remove after bench verification. Build and device tests pending.

## v0.4.8-display-fix-pilot
[表示方向選択とちらつき低減](V0_4_8_DISPLAY_FIX_JA.md). REC+M1 selects rotation 1; REC+M2 selects 3, persisted. Dirty-field redraw and tiled waveform. Web test retained. Build/device verification pending.

## v0.4.9-module-service-pilot
[本体ボタンによる特殊操作](V0_4_9_MODULE_SERVICE_JA.md). GPIO35 + M1/M2/M4 at startup; GPIO0 alternate only after reset in 2s window. REC reserved for recording; previous REC-based service shortcuts obsolete. Build/device pending.

## v0.4.10-power-pilot
[電源・Deep Sleep検証](V0_4_10_POWER_PILOT_JA.md). Display direction and flicker resolved per user report. Preserve validated UI; add safe pad hold and EXT0 GPIO restoration. USB-connected sleep remains blocked. Compile and device validation pending.

## v0.4.11-power-hold-pilot
[Power 3秒長押し](V0_4_11_POWER_HOLD_JA.md). Idle sleep request requires fresh 3-second hold then release; wake and active-operation STOP unchanged. Build/device pending.

## v0.4.12-usb-sleep-pilot
[USB給電時Deep Sleep検証](V0_4_12_USB_SLEEP_JA.md). Temporary USB sleep override enabled; 3-second hold and other guards unchanged. Build/device pending.

## v0.4.13-rec-chord-pilot
[REC押しながらM1–M4選択](V0_4_13_REC_CHORD_JA.md). Held REC modifier, select on M press, release then MIC PTT after REC READY. Build/device pending.

## Current: v0.4.14-ptt-diagnostic-pilot
[PTT入力・録音開始診断](V0_4_14_PTT_DIAGNOSTIC_JA.md). Active-high GPIO39 retained; nonblocking serial trace and ptt command. Device/build pending.
