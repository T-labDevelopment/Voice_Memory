# v0.4.8-display-fix-pilot — 2026-12-05 JST
Parent e83c5a8ec48c29d9e7fa2c07dbb1f7da73e41546. User reports display orientation still incorrect and visible flicker.
## Orientation
Previous source already used setRotation(3). Exact flashed binary and reason for mismatch are unverified. Both horizontal modes (1,3) now selectable on boot and persisted in separate NVS namespace voicedisp / rotation. Default 3. REC+M1 selects 1; REC+M2 selects 3; hold until splash then release. Ambiguous combinations ignored. REC+M4 Web test unchanged. Normal and web modes use the same orientation before logo. Serial prints firmware version and TFT rotation. If NVS write fails selection is applied for this boot only, with serial diagnostic. No recording or existing settings migration.
## Flicker
Existing 200ms UI refresh was clearing most of the display before redrawing it. Maintain controller cadence (5Hz), no panel scan-rate change. Cache opaque fixed-width text fields; redraw only changed text, incrementally fill/erase progress bar. Clear time/waveform region only on active/idle layout transitions. Waveform composed in six-row RGB565 tiles (1,944 bytes scratch, no full-screen framebuffer); unchanged snapshots skipped, no separate erase pass. Minor residual tearing possible, not a vsync solution. Layout, splash, waveform content, PTT, storage, Web audio test and hardware pins unchanged.
## Verification
Git source readback and diff verification; Arduino compile and assembled device test pending. tests/display_orientation_test.cpp added; not yet run. Check direction 1/3, persistence after restart, logo and web mode, idle flicker and waveform during REC/PLAY. No erase-all-flash needed.
Refs: https://github.com/adafruit/Adafruit-ST7735-Library/blob/1.11.0/Adafruit_ST7789.cpp
https://learn.adafruit.com/adafruit-gfx-graphics-library/minimizing-redraw-flicker
