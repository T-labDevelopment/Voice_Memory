# VoiceMemory ESP32 V2 — 試作部品表・調達基準（2026-11-29）

## 新版の命名
- 現行「ESP32 T-Display Rev.A」試作ハードウェア構成を **VoiceMemory ESP32 V2** として今後の開発・調達の主対象とする。
- 過去の **CH32V003版 v2** は異なるハードウェアの履歴であり、上書きしない。今回の命名は旧開発履歴の改竄を意味しない。
- 筐体／シルク上の旧表記も直ちには書き換えず、発注済みPCBとGerberの同一性を守る。

## 出典・正本
- KiCad正本：`hardware/source-archives/tdisplay-order-candidate-2026-11-25/VoiceMemory_TDisplay-2026-11-25_003943.zip`
- 設計ZIP SHA-256：`f7561826441107d77bcbede8634250e86420abd37bfc5c8dd7e0980d2499f99b`
- 発注用Gerber正本：`hardware/source-archives/tdisplay-order-candidate-2026-11-25/PCB(2).zip`
- 製造済み・発注済み対象：5枚、2層、青色、PCB厚1.2mm（ユーザー指定）。
- PCB正本のフットプリントを実数集計：52（うち機械取付穴4を除き**実装部品48点**）。調達分類：**27行**。
- **チップ抵抗22点、コンデンサ10点、その他16点**。取付穴は部品点数に含めず、M4締結部材は別管理。
- 金額は調査時点に確認した販売形態だけ登録した暫定値で、未確認品を「0円」として総額算出しない。

## 編集可能な成果物
- `hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_Prototype_Procurement_2026-11-29.xlsx`：1台分と5台分の調達、予備、購入包装、価格確認状況の管理。
- `hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_BOM_2026-11-29.csv`：基板パッド／部品リファレンスとフットプリントのBOM。
- `hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_Procurement_2026-11-29.md`：製品URL、調達上の注意、未検証事項。
- `hardware/esp32_v2/prototype_procurement_2026-11-29/build_voicememory_v2_bom.py`：作成スクリプト（再現性・Git差分管理用）。

## 未解決事項
1. RJ45 J1/J2の取付穴12.70mm・端子列の機械寸法に一致する販売品の特定を優先。秋月7810-8P8Cは公開寸法から互換と断定できない。
2. TENSTAR Classic T-Display 16MB版と基板ピン形状・給電接続の現物確認。
3. MCP6002-I/P（DIP8）店舗在庫、RV2、12mmスイッチの実部品との端子形状照合。
4. チップ抵抗・コンデンサの具体商品、入数、最新価格、発注前の在庫検証。製造済みPCB以外は未発注。
5. 電池とケーブル、M4支持部材はPCB部品表とは別に見積もる。

## 変更の範囲
本コミットは調達情報と命名の追加のみ。KiCad回路、PCB配置、配線、発注Gerber、旧版CH32V003構成は不変更。ERC/DRCの再実行を実施済みとは扱わない。
