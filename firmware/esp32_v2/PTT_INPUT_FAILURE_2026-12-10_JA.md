# PTT入力不動作 実機検証記録 — 2026-12-10 JST
## ユーザー報告
マイク接続、PTT端子の直接短絡とも反応を確認できない。J1/J2の取り違えも考慮して同様に検証済み。実際の書き込みバージョン、GPIO電圧、抵抗測定値は未報告。
## PCB照合
基準 c38ac5d808fb84ec0fbdc667f2e42a59ea5824c3、hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pcb。
J1 pad3 MIC_PTT、J2 pad3 RIG_PTT、双方pad4 PTT_GND。K1 pad10 MIC_PTT / pad9 RIG_PTT、無励磁NC経由ではJ2側短絡も伝達するため独立検証ではない。R18 0RはB.Cu、pad1 PTT_GND、pad2 GND_AUD、at(110.7875 74.139)。R17 pad1 +3V3, pad2 PTT_SENSE_HIGH; Q2 PCB pad1 GND_AUD, pad2 PTT_SENSE_HIGH, pad3 PTT_BASE; MOD1 pad8 PTT_SENSE_HIGH=GPIO39。対象ネットの配線セグメントを確認、物理導通や実装状態は未確認。
## 次の試験（無線機・マイクを外す）
1. 電源OFFでR18両端とJ1 pad4〜GND_AUDの導通を確認。
2. USB給電でR17 pad1 +3.3V、pad2の対GND_AUD電圧をPTT解放/入力接地時に測定。
3. J1 pad3（またはR16 pad1）を確実なGND_AUDに1kΩ程度を介して接地し、PTT_GND経路を切り分ける。ピン確認、無線機/マイク取り外し必須。外部電圧印加なし。
4. R17 pad2のLOW/HIGH変化を確認後、MOD1 GPIO39実端子と比較。電源OFFで導通確認。GPIO39が変化するのに画面/serial pttが変化しない場合はファーム・端子対応を再調査。
原因の確定なし。R18未実装やQ2不良は仮説。回路・ファーム変更なし。v0.4.14診断版の実機動作未確認。
