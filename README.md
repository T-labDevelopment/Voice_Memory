# Voice_Memory — 主開発：ESP32 T-Display V2

**2026-11-29：現在のESP32 T-Display（16MiB）構成を「VoiceMemory ESP32 V2」と命名。** 既存のCH32V003系v1/v2と混同しないよう、部品表と調達計画をESP32版専用ディレクトリに管理します。既存のKiCad・Gerber製造原本は変更しません。

## ESP32 V2 試作部品調達
- [ESP32 V2 部品調達計画（Excel・編集可能）](hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_Prototype_Procurement_2026-11-29.xlsx)
- [BOM（CSV・KiCad基板抽出）](hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_BOM_2026-11-29.csv)
- [調達先・照合事項](hardware/esp32_v2/prototype_procurement_2026-11-29/VoiceMemory_ESP32_V2_Procurement_2026-11-29.md)
- [試作構成V2の管理記録](releases/esp32-v2-prototype-bom-2026-11-29/README.md)

## 製造基準・履歴
- [2026-11-25 発注Gerber受領・検証](releases/esp32-tdisplay-orderfiles-check-2026-11-25/ORDER_STATUS_JA.md)
- [2026-11-25 00:39 KiCad設計原本](hardware/source-archives/tdisplay-order-candidate-2026-11-25/VoiceMemory_TDisplay-2026-11-25_003943.zip)
- [発注用Gerber正本 PCB(2).zip](hardware/source-archives/tdisplay-order-candidate-2026-11-25/PCB(2).zip)
- [2026-11-24 23:41 GPIO検証版](releases/esp32-tdisplay-preorder-pin-audit-2026-11-24/README.md)
- [2026-11-24 旧Prototype設計](releases/esp32-tdisplay-prototype-ordered-2026-11-24/README.md)
- [旧CH32V003版の製造履歴](releases/v2-manufacturing-approved-2026-11-11/README.md)

JLCPCB注文済みPCBは5枚・青色・厚1.2mm（ユーザー指定）で、2026-11-25付の支払い済み画面を確認。製造用データと注文内容の履歴を固定し、ESP32 V2命名によってPCB・回路図・Gerber自体は変更しません。

`main`への統合は許可があるまで実施しません。

## 2026-12-01 組立チェック・手持ち在庫照合
- [組立部品表・在庫照合Excel（1台分／5台分、27種）](hardware/esp32_v2/assembly_2026-12-01/VoiceMemory_ESP32_V2_組立部品表_在庫照合_2026-12-01.xlsx)
- [PCB実装48点のチェックCSV](hardware/esp32_v2/assembly_2026-12-01/VoiceMemory_ESP32_V2_組立チェック_2026-12-01.csv)
- [出典・コード表記と注意点](hardware/esp32_v2/assembly_2026-12-01/README.md)

各抵抗・コンデンサには3桁コード、抵抗には4桁コードも参考表示。特に103は抵抗10kΩ／コンデンサ10nFと意味が異なり、実際のチップに印字されない場合もある。R18(0Ω)はPCB裏面(B.Cu)実装。

## 2026-12-02 マルツ調達候補（除外指定7定数を反映）
- [残部品11種・Excel在庫照合表](hardware/esp32_v2/procurement_marutsu_2026-12-02/VoiceMemory_ESP32_V2_マルツ残部品11種_2026-12-02.xlsx)
- [残部品11種・CSV](hardware/esp32_v2/procurement_marutsu_2026-12-02/VoiceMemory_ESP32_V2_マルツ残部品11種_2026-12-02.csv)
- [出典と除外条件・購入前注意](hardware/esp32_v2/procurement_marutsu_2026-12-02/README.md)

除外：0805抵抗10k/4.7k/22k/1k/100k、0805の10µF、THT電解100µF。対象は0805抵抗5種類・0805コンデンサ5種類・1206コンデンサ1種類、合計11種類、1台14点／5台70点（予備なし）。型番はマルツ掲載を確認した**候補**であり、購入・在庫確保は未実施。基板の元KiCad/Gerberは変更しない。

## 2026-12-02 秋月・千石の単店集約再検討
- [千石電商1店舗に集約する候補／未解決一覧（Excel）](hardware/esp32_v2/procurement_sengoku_2026-12-02/VoiceMemory_ESP32_V2_千石単店調達_照合結果_2026-12-02.xlsx)
- [同内容CSV](hardware/esp32_v2/procurement_sengoku_2026-12-02/VoiceMemory_ESP32_V2_千石単店調達_照合結果_2026-12-02.csv)
- [調達判定と未解決条件](hardware/esp32_v2/procurement_sengoku_2026-12-02/README.md)

前回の11種類は千石の掲載品に値とサイズが一致する8品目、50V/X7Rから10V/SLへの仕様変更を伴う2品目、1206 1µFの掲載適合品未発見1品目と判定。全11品目の一店舗調達成立／即納確保とは**判定していない**。基板・旧BOMは変更せず。

## 2026-12-10 確定版KiCad編集用プロジェクト

[最新確定版の回路図・PCB・プロジェクト・専用ライブラリ一式](hardware/kicad/voicememory_tdisplay/order_candidate_2026-11-25/) を同一ディレクトリに集約。原本ZIP・Gerber・設計内容は変更なし。旧版との混同を避けるため、現行設計はこのディレクトリを参照する。
