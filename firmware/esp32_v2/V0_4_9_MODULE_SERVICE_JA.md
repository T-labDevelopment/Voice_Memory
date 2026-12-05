# v0.4.9-module-service-pilot — 2026-12-05 JST
Parent 0a7a33f483c4ee2a89563359e4b81432f9553438. User request: REC must be reserved for recording; use the two T-Display onboard buttons as service modifiers.
## Operation (replaces all prior REC-based startup shortcuts)
GPIO35 onboard button + M1: rotation 1; + M2: rotation 3; + M4: Web audio test (only when compiled in). Hold GPIO35 and channel while powering on, release at splash. GPIO0 onboard BOOT button is an alternative modifier only after ESP32 ROM boot: release during power/reset, press GPIO0 and channel within the 2-second firmware startup window. Never hold GPIO0 at power-on/reset: bootloader mode risk. Either one of the module buttons, not both. REC/M3/WAKE or multiple channels reject selection. No shortcut during normal recording/playback. Normal startup waits up to 2 seconds; valid chord accepted after 40ms stability. Existing controller fresh-release gate unchanged. REC remains recording-only during normal operation; normal REC+channel has no service function.
## Implementation
Board.h adds GPIO35/0. GPIO35 input only with board pull-up; GPIO0 INPUT_PULLUP after ROM. BootControlPolicy.h, BootControls.h/.cpp centralize selection. Display receives selected rotation; existing voicedisp/rotation NVS retained, default 3. Web module no longer reads REC/M4 independently. WEB mode remains read-only, no radio connected. VM_WEB_AUDIO_TEST=0 disables web selection. Existing dirty redraw, waveform, PTT, storage, logo and hardware unchanged. Earlier v0.4.7/0.4.8 shortcut instructions historical. Arduino build and hardware not tested; actual onboard buttons and wake external pull-up on assembled unit need confirmation. Host test source exhausts all 256 key combinations for both Web enable states; not executed here.
## Sources
https://wiki.lilygo.cc/products/t-display-series/t-display/
https://github.com/Xinyuan-LilyGO/TTGO-T-Display
https://docs.espressif.com/projects/esptool/en/latest/esp32/advanced-topics/boot-mode-selection.html
https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html

## 2026-12-05 追記
ユーザー報告: 表示方向・ちらつきの解消を確認。個別の試験項目は引き続き確認する。
