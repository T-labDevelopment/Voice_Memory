# VoiceMemory ESP32 V2 v0.4.0 integrated pilot
2026-12-04. Arduino IDE 2.3.11 fixed; Arduino ESP32 core 3.3.13 fixed. Classic ESP32 16MiB, no S3. Parent 13ec472b5964a5c2693f9b52c331ddc316c92836. Hardware/partition/GPIO/old CH32/main unchanged.
## Functional modules
Worker (FreeRTOS core 0 single I/O job), Controller (loop/core 1 controls transitions and GPIO), PttControl (single GPIO owner), AudioCapture and AudioPlayback (optional worker hooks; legacy bench preserved), Storage (unchanged A/B format), Display (separate TFT task, latest-frame queue), Settings (NVS selection and loop interval), Power (USB ADC and EXT0 sleep), Service (serial commands), AppConfig (pilot tunables).
## IDE setup
Arduino IDE 2.3.11; board ESP32 Dev Module / classic 16MB; ESP32 core 3.3.13; local partitions.csv mandatory (voice 0x400000/8MiB); erase-all OFF. Libraries: Adafruit ST7735 and ST7789 Library 1.11.0; Adafruit GFX Library 1.12.4; Adafruit BusIO 1.17.4. Install these versions; library metadata may request additional example dependencies (not used by sketch). SPI pins fixed to 18/19/5, DC16/RST23/BL4. Adafruit init(135,240), rotation 1, panel inversion/offset and actual clone compatibility require test. ASCII UI; no Japanese font specified for final display.
## Pilot operations (provisional; exact historical gestures not recovered)
- IDLE M1..M4 short press: play selected recording; long >=700ms: loop playback. Any channel press during active operation cancels (release does not restart). REC: select record slot, M1..M4 release chooses slot and prepares inactive bank; wait REC READY. PTT press starts ADC; release saves variable length. Max 120s if ADC IRAM-safe; otherwise 8s RAM fallback, shown as limit. REC cancels before commit; WAKE stops active operation (during SAVING finish transaction). No auto-record upon wake/boot.
- Normal NC mic/PTT passthrough. Before REC READY, relay energized with PTT released; never assert auto PTT while recording. At recording limit while mic held, hold relay until released. Playback prevalidates CRC and initializes DAC before relay switching; relay settle 50ms, optional auto PTT, lead 120ms, playback, PTT off, relay release 40ms. Manual MIC PTT aborts playback; auto PTT released first; NC returns after delay. Loop gap default 5s (1..60s configurable); auto PTT OFF and relay NC between transmissions. GPIO states are commands not physical feedback. TX maximum software deadline 122s. A stuck MCU or power loss is not guaranteed safe by software; monitor actual output.
- Default TX INHIBIT every boot; physical playback exercises audio/relay but no auto PTT. Only on bench/dummy load, serial 115200 newline: tx test on (idle, mic released, init OK), tx off, status, stop, gap 1000..60000. Enable state NOT saved. Real transmitter operation must be separately approved after validation. AppConfig::TxEnabledAtBoot remains false.
- Sleep: SW6 when idle and USB absent (ADC thresholds provisional; 3 samples); release SW6, then deep sleep via GPIO36 EXT0 LOW, backlight off, auto PTT and relay off. USB present/unknown blocks sleep. No automatic idle sleep by default; no wake by USB guaranteed. Settings store channel and interval only, never resume TX or loop after reset.
- Display: M1..M4, REC READY, REC, SAVING/SAVED, PLAY, LOOP WAIT, AUTO/MIC PTT separately, relay command, USB, error, progress. Queued playback count is not exact DAC emitted count. UI drawing does not own GPIO26/33. TFT task initialization result only indicates task creation, not actual panel health. No physical panel feedback.
## Verification and blockers
Source added and reviewed for module separation, no hardware changes. Actual Arduino build and hardware tests not yet executed. No Arduino toolchain in current environment. IRAM SDK flag may disable full-length capture on standard Core. Do not force macro; need verified SDK or alternate recorder. ADC/Flash timing, boot/reset pins, relay and TLP592A polarity/electrical timing, USB detection, mic bias, DAC output, TFT, PTT supervision under load and sleep all require bench test. 8s RAM allocation can fail. Software fault handling cannot guarantee safe hardware in a CPU lockup. Flash erase preparation may be lengthy; REC READY only after prepare. Power loss during save may preserve old slot by design, not yet measured.
## Test order
1. Compile exact versions; verify partition offsets and 16MB flash, serial logs, display.
2. No radio: test manual GPIO39, SW1..6, GPIO26 always LOW at boot, relay NC/ON, PTT priority and timeouts with oscilloscope. TX test on only with dummy load and supervised setup.
3. Record short M1..M4, release save, replay, reset/load, replace/cancel/power-cut. Test 8/30/60/120s if IRAM flag permits. Test max while PTT held; no unexpected rig transmission.
4. Loop 5s/changed gap, stop by any M, REC, WAKE, MIC PTT; verify actual relay/PTT release and no auto-resume.
5. USB/battery detection and GPIO36 sleep/wake. Validate actual 5V header voltage, module 3.3V rail and ADC threshold. No battery gauge (no confirmed battery sense assignment).
6. Only after bench success consider TxEnabledAtBoot change and real radio.
Prior pilot: V0_3_0_AUDIO_ENGINE_JA.md. User can build legacy serial bench by AppConfig::LegacyBench=true. This is a candidate, not release/validated.
References: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc_continuous.html
https://github.com/adafruit/Adafruit-ST7735-Library/releases/tag/1.11.0
https://github.com/adafruit/Adafruit-GFX-Library/releases/tag/1.12.4
https://github.com/adafruit/Adafruit_BusIO/releases/tag/1.17.4

## v0.4.1 review corrections
- KeyGestures.h: press/release origin tracking; button used to stop playback cannot start another playback upon release. Reject multi-key gesture. Boot held keys ignored.
- PttControl: periodic esp_timer task checks raw MIC input, 100ms controller heartbeat and maximum TX interval; GPIO26 LOW if tripped. If monitor startup fails, auto PTT unavailable and controller faults. This software timer is not independent hardware protection; cannot guarantee operation during cache/CPU failure. GPIO33 restored by normal controller.
- Serial status only while idle; replies sent only if serial buffer has space. Inactive-bank erase cancellable between sectors.
- Tests: tests/policy_test.cpp, standard C++ host unit tests for gesture and guard decisions. Hardware integration not covered.
- No new hardware/partition changes. Build versions unchanged.

## v0.4.2
[検証結果・パーティション訂正](V0_4_2_VERIFICATION_JA.md) が現行。旧版のNVS/PHY配置は使用しない。録音領域は不変。ホスト方針単体テストPASS、Arduinoコンパイル・実機未実施。
