# Voice_Memory — ESP32 T-Display V2

アマチュア無線機向けのボイスメモリーユニット開発プロジェクト。マイクと無線機の間に接続し、音声の録音・再生、PTT制御を行う。旧HK829代替／CH32V003系の設計履歴は保持し、現行T-Display版とは区別して管理する。

**最終更新：2026-12-10｜現行機：VoiceMemory ESP32 V2（Classic ESP32 T-Display・16MiB）｜試作・実機検証段階**

## 現行構成・開発状況

| 項目 | 内容 |
|---|---|
| ハードウェア | Classic ESP32 T-Display 16MiB、内蔵フラッシュ使用（外付けSPI Flashなし） |
| 操作 | TFT、REC、M1〜M4、SLEEP/WAKE |
| 音声・PTT | ADC録音、DAC再生、K1リレーによる音声/PTT切替、U3フォトMOSによる自動PTT |
| 接続 | J1（MIC IN）／J2（RIG OUT）、8P8C専用配列 |
| PCB | 2層、約80.01 × 100.00 mm |
| 製造条件 | 試作5枚・青色・厚1.2 mm（ユーザー指定）。設計データの板厚設定1.6 mmとは区別 |
| 開発環境 | KiCad 10系、Arduino IDE 2.3.11（既存開発環境）。ESP32 Core等の依存情報はFW側資料を参照 |
| 現行ファームウェア | v0.4.14-ptt-diagnostic-pilot（Git登録版、実機検証中） |

ユーザー報告により試作機への初回書き込み、表示方向・ちらつき改善を確認。現在の検証課題はマイクPTT検出と録音開始。全機能の実証・量産承認は未完了。低コストVM-120準拠案は別検討であり、本T-Display版の確定仕様へ混在させない。

## 1. 確定版KiCad・製造データ

設計正本は **2026-11-25 00:39版**。2026-12-10に回路図・PCB・プロジェクト・専用ライブラリを同一ディレクトリに集約した。既存PCB、設計ZIP、Gerberは変更していない。編集時は以下のプロジェクトファイルをKiCad 10で開く。

| データ | 参照先 |
|---|---|
| 編集用一式 | [確定版KiCadディレクトリ](https://github.com/T-labDevelopment/Voice_Memory/tree/work/esp32-v2-firmware-2026-12-04/hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25) |
| プロジェクト | [VoiceMemory_TDisplay.kicad_pro](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pro) |
| 回路図 | [VoiceMemory_TDisplay.kicad_sch](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_sch) |
| PCB | [VoiceMemory_TDisplay.kicad_pcb](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/VoiceMemory_TDisplay.kicad_pcb) |
| 元データ | [VoiceMemory_TDisplay-2026-11-25_003943.zip](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/source-archives/tdisplay-order-candidate-2026-11-25/VoiceMemory_TDisplay-2026-11-25_003943.zip) |
| 製造正本 | [PCB(2).zip](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/source-archives/tdisplay-order-candidate-2026-11-25/PCB%282%29.zip) |
| 同一性確認 | [FINAL_SOURCE_MANIFEST_2026-12-10.json](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/FINAL_SOURCE_MANIFEST_2026-12-10.json) |
| 発注・検証履歴 | [ORDER_STATUS_JA.md](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/releases/esp32-tdisplay-orderfiles-check-2026-11-25/ORDER_STATUS_JA.md) |

専用シンボル・フットプリント・fp-lib-table・sym-lib-tableを含む設計関連11ファイルは原本ZIPの収録情報と照合済み（サイズ・CRC32一致、既存Git blobを再利用）。今回のKiCad GUI起動、ERC/DRC再実行は未実施。旧PCB(1).zipは空のため不採用。ルート直下の旧版回路図や11月24日旧試作PCBを現行版として使用しない。

## 2. 部品調達・組立

現在の購入候補は千石電商に集約。5台分の不足は10種類・60点、購入単位に合わせ85点、参考合計1,061円（税込・送料別、12月2日時点の記録）。1µF（C11/C19、1206）は手持ち在庫ありとして購入対象外。実装仕様は維持する。その他の除外指定：抵抗10kΩ・4.7kΩ・22kΩ・1kΩ・100kΩ、MLCC 10µF、THT電解100µF。抵抗±5%品・一部10V SLコンデンサは試作用代替候補。店頭在庫・実機適合性は未確定。

- [最新千石購入候補CSV（1µF除外済み）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-sengoku-single-shop-2026-12-02/hardware/esp32_v2/procurement_sengoku_2026-12-02/SENGOKU_SUBSTITUTION_2026-12-02.csv)
- [組立部品表・在庫照合（Excel）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/esp32_v2/assembly_2026-12-01/VoiceMemory_ESP32_V2_組立部品表_在庫照合_2026-12-01.xlsx)
- [組立チェックリスト（CSV）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/esp32_v2/assembly_2026-12-01/VoiceMemory_ESP32_V2_組立チェック_2026-12-01.csv)
- [初期BOM・調達計画（履歴）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_Prototype_Procurement_2026-11-29.xlsx)
- [マルツ調達候補（旧11種類・履歴）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/esp32_v2/procurement_marutsu_2026-12-02/README.md)
- [秋月・千石比較（旧11種類・履歴）](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/hardware/esp32_v2/procurement_sengoku_2026-12-02/README.md)

R18（0Ω）は裏面実装。部品の印字だけでなく包装ラベル・実測で識別する。

## 3. マイク接続・結線仕様

現行文書：**VM-WIR-001 Rev.C（2026-12-07）**。ICOM IC-7300、YAESU FT-857D/FTDX10、ADONIS向け変換ケーブル、RJ45番号識別図、導通検査を扱う。Gitには仕様書の記録を収録（PDF・生成用Python実体は未登録）。

- [結線仕様書 Rev.C 管理記録](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-sengoku-single-shop-2026-12-02/hardware/esp32_v2/mic_wiring_spec/VM-WIR-001_RevC.md)
- [Rev.B 確定KiCad照合記録](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-sengoku-single-shop-2026-12-02/hardware/esp32_v2/mic_wiring_spec/VM-WIR-001_RevB.md)

| VM接点 | J1 / J2 信号 |
|---|---|
| 1 | GND_AUD |
| 2 | MIC_AUDIO / RIG_AUDIO |
| 3 | MIC_PTT / RIG_PTT |
| 4 | PTT_GND |
| 5 | MIC_UP |
| 6 | MIC_DOWN |
| 7 | UD_COMMON |
| 8 | MIC_DC_PASS |

LAN機器に接続しない。無線機別の変換配線が必要。機種別コネクタの接点番号・向き・導通は現物で確認する。R18で音声GNDとPTT GNDを共通化。PIN8はマイク用電源の通過線でVM本体の給電端子ではない。ICOM録音時のマイクバイアスとPTT認識は実機検証課題。無線機へ接続する前に単体検査を行う。

## 4. ファームウェア

- [ファームウェアREADME・バージョン履歴](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/firmware/esp32_v2/README.md)
- [Arduinoスケッチ一式](https://github.com/T-labDevelopment/Voice_Memory/tree/work/esp32-v2-firmware-2026-12-04/firmware/esp32_v2/VoiceMemory_ESP32_V2)
- [v0.4.14 PTT入力・録音開始診断](https://github.com/T-labDevelopment/Voice_Memory/blob/work/esp32-v2-firmware-2026-12-04/firmware/esp32_v2/V0_4_14_PTT_DIAGNOSTIC_JA.md)

現行Git版はPTT検出（GPIO39）を診断する段階。RECを押しながらM1〜M4を選択する操作、3秒長押しによる電源操作等の履歴をFW側で管理。最新コミットのビルド・実機動作がすべて検証済みという意味ではない。確定KiCad基板をピン割当の基準とする。

## 5. Git運用・開発履歴

| ブランチ | 用途 |
|---|---|
| [main](https://github.com/T-labDevelopment/Voice_Memory/tree/main) | プロジェクト案内（README）。開発データの統合は未実施 |
| [work/esp32-v2-sengoku-single-shop-2026-12-02](https://github.com/T-labDevelopment/Voice_Memory/tree/work/esp32-v2-sengoku-single-shop-2026-12-02) | 調達・組立・結線仕様書、確定KiCad |
| [work/esp32-v2-firmware-2026-12-04](https://github.com/T-labDevelopment/Voice_Memory/tree/work/esp32-v2-firmware-2026-12-04) | ファームウェア実機検証、確定KiCad |
| [work/tdisplay-esp32-orderfiles-check-2026-11-25](https://github.com/T-labDevelopment/Voice_Memory/tree/work/tdisplay-esp32-orderfiles-check-2026-11-25) | 発注原本の履歴 |
| [fix/v1-cap-min0805-2026-11-10](https://github.com/T-labDevelopment/Voice_Memory/tree/fix/v1-cap-min0805-2026-11-10) | 旧HK829代替・CH32V003系の履歴 |
| [release/v2-manufacturing-approved-2026-11-11](https://github.com/T-labDevelopment/Voice_Memory/tree/release/v2-manufacturing-approved-2026-11-11) | 旧CH32V003版の製造履歴 |

過去のローカルGit履歴・タグは旧作業ブランチの `history/` bundleに保全。GitHub上のスナップショット用コミットSHAは元履歴と異なる場合がある。既存の検証済み構成を無断で変更せず、設計・製造原本を保持する。mainへの開発データ統合は別途指示があるまで行わない。

## 6. 未解決・検証事項

- マイクPTT検出・録音開始（現在の診断対象）。
- ICOM等の録音時マイクバイアス、再生音量・歪み、自動PTT、手動PTT割込み。
- 機種別ケーブルの実機導通・誤接続防止、低出力／ダミーロードでの送信試験。
- 最新確定版のERC/DRC再実行・KiCad実起動確認。
- 依存ライブラリ・Coreの実ビルドと全機能の回帰試験。

2026-12-10のREADME改訂は参照先と状況の整理のみ。回路図・PCB・Gerber・ファームウェア本体の変更、発注、量産承認は行っていない。
