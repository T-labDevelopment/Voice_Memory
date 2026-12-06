# VM-WIR-001 Rev.B — 確定版KiCad原本照合

2026-12-07。Rev.Aの接続表を維持し、参照正本を回路図・PCBの両方へ明示する。設計変更なし。

- 基準コミット: 7a569ea2669fd37a0eeadc4f3d2b08ac944ae97d (work/esp32-v2-firmware-2026-12-04)
- 設計原本: hardware/source-archives/tdisplay-order-candidate-2026-11-25/VoiceMemory_TDisplay-2026-11-25_003943.zip (Git blob 186dbc828a7cc26537d6d8a5bd4d181261bb6cba)
- 製造用Gerber: 同ディレクトリ PCB(2).zip (Git blob 3083c4ee5f84d8d5d125c6a455c62440f1559876)
- 回路図: ZIP内 VoiceMemory_TDisplay.kicad_sch, 205122 bytes, CRC32 2EB15343。Gitの hardware/kicad/voicememory_tdisplay/preorder_pin_verified_2026-11-24/VoiceMemory_TDisplay.kicad_sch (blob 279884c7ee6f3aaaf4b6d2314271544945e4499e) とサイズ・CRC32一致。
- PCB: ZIP内 VoiceMemory_TDisplay.kicad_pcb, 711463 bytes, CRC32 69D088E5。Gitの hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pcb (blob 3e891bb5bf7efb5a8f9664a1bf6ef3317fd75901) とサイズ・CRC32一致。
- 調達ブランチの上記原本・展開ファイルのblobも一致。

## 照合結果
|PIN|J1回路図・PCB|J2回路図・PCB|ICOM IC-7300|YAESU FT-857D/FTDX10|
|---:|---|---|---:|---:|
|1|GND_AUD|GND_AUD|7|4|
|2|MIC_AUDIO|RIG_AUDIO|1|5|
|3|MIC_PTT|RIG_PTT|5|6|
|4|PTT_GND|PTT_GND|6|7|
|5|MIC_UP|MIC_UP|3|2|
|6|MIC_DOWN|MIC_DOWN|NC|1|
|7|UD_COMMON|UD_COMMON|NC|8|
|8|MIC_DC_PASS|MIC_DC_PASS|2|3|

回路図のRJ45シンボル端子座標とグローバルラベルを照合、PCBのJ1/J2パッドネットと一致。R18はPTT_GND–GND_AUD、K1とU3もPCBパッドネットを確認。外部結線はRev.Aから変更なし。旧版の汎用回路図は基準にしない。

## 配布データ
- VoiceMemory_Mic_Wiring_RevB.pdf SHA256 fc4fdadae7c1be2fc26a3394e73fb021d6887a0a28007f37a9ed2028dc007075
- VoiceMemory_Mic_Wiring_RevB.py SHA256 eb4e872a2e461190cc2ed09c8afb56eda463d5735664684a445461884b87102b
A4 4ページ、全ページレンダリング確認。PDF/Python本体のpushは未実施。今回のERC/DRC再実行、実機接続、送信試験、HM-219録音時バイアス確認は未実施。main統合なし。
