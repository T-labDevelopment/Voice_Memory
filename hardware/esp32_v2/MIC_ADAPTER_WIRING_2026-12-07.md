# T-Display V2 microphone adapter wiring (2026-12-07)

Basis: ordered PCB hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pcb at b3cbca3c0f0c23c283988f59d067e40cd4066d05. No PCB changes. Connector contact numbers, not solder-side positions.

| VM J1/J2 8P8C | VM net/function | ICOM IC-7300 round 8P | YAESU FT-857D/FTDX10 8P8C |
|---:|---|---|---|
|1|GND_AUD|7 MIC GND|4 MIC GND|
|2|MIC_AUDIO/RIG_AUDIO|1 MIC|5 MIC|
|3|MIC_PTT/RIG_PTT|5 PTT|6 PTT|
|4|PTT_GND|6 PTT GND|7 GND|
|5|MIC_UP|3 UP/DOWN combined|2 UP|
|6|MIC_DOWN|NC|1 DOWN|
|7|UD_COMMON (isolated passthrough)|NC|8 FAST|
|8|MIC_DC_PASS|2 +8V|3 +5V|

ICOM pins 4 SQL and 8 AF OUT intentionally omitted in basic cable. If needed, separate unused VM 6/7 passthroughs could be evaluated. Do not short. Mic-side and radio-side adapters use same mapping; connectors differ in gender. R18 joins PTT_GND and GND_AUD. Do not connect standard straight cable between YAESU radio and VM. Power VM separately. Pin 8 DC passthrough not a VM supply.

Important unresolved issue: HM-219 schematic shows only MIC and MICG to element, no separate +8V supply to element. During K1 switching, original radio MIC-line bias may be disconnected from microphone, causing loss of recording. Verify MIC DC voltage and recording level, consider separately switched mic-side bias from +8V via suitable current-limiting resistor if required; do not apply +8V directly or add permanent unverified bias. Check PTT, DC isolation, output level, GND compatibility and pin continuity before attaching radio. No physical validation.

Sources:
- https://icomuk.co.uk/files/icom/PDF/productManual/IC-7300_ENG_BM_11.pdf p.72/73
- https://www.yaesu.com/jp/manuals/yaesu_m/FT-857D_J.pdf p.13
- https://www.yaesu.com/Files/4CB893D7-1018-01AF-FA97E9E9AD48B50C/FTDX10_OM_ENG_EH076H202_2307A-LS-1.pdf p.10
- https://elsinga.net/downloads/ic7300/Mods/HM-219%20Schematic.pdf Icom America schematic (2018).
Manual text checked; screenshots of the three operation manuals failed to load. HM-219 schematic screenshot checked.
