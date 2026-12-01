# VoiceMemory ESP32 V2 — マルツ残部品ピックアップ（2026-12-02）

## 元資料と適用範囲
- 2026-11-25発注済みKiCad原本のPCBと、2026-11-29付BOM／2026-12-01付組立チェックリストを基準とする。
- ユーザー指定により **抵抗10kΩ・4.7kΩ・22kΩ・1kΩ・100kΩ、MLCC 10µF、THT電解100µF** を購入候補から除外する。除外は基板へ実装不要という意味ではない。
- 残る抵抗5種、MLCC6種（うち1µFのみ1206）をマルツ商品ページで照合。11行、実装数量は1台14点／5台70点（予備なし）。
- 「0803」という呼称は今回のKiCadフットプリント表記と相違する。現物設計の **0805（EIAインチ表記／2012メートル法）** を優先。C11,C19は**1206（3216メートル法）**。
- R18 0ΩはPCB裏面。その他はPCB表面。
- 価格・在庫・最小購入数量は変動するため本版では購入を確約せず、最新情報は発注時確認。特にC15・C14は掲載時にMOQ25個／10個の例を確認。

## マルツ掲載候補一覧（いずれも正式部品型番）
| Ref | 値 | メーカー型番 | マルツURL |
|---|---|---|---|
| R18 | 0Ω | KOA RK73Z2ATTD | https://www.marutsu.co.jp/pc/i/2690866/ |
| R13 | 330Ω | ROHM MCR10EZPF3300 | https://www.marutsu.co.jp/pc/i/2181969/ |
| R11 | 820Ω | ROHM MCR10ERTF8200 | https://www.marutsu.co.jp/pc/i/13288945/ |
| R20/R21 | 2.2kΩ | ROHM MCR10EZPF2201 | https://www.marutsu.co.jp/pc/i/2181965/ |
| R9/R16 | 47kΩ | Vishay CRCW080547K0FKEA | https://www.marutsu.co.jp/pc/i/1652630/ |
| C12 | 4.7nF 50V X7R | KEMET C0805C472K5RECTU | https://www.marutsu.co.jp/pc/i/49012128/ |
| C15 | 10nF 50V C0G | Murata GRM2195C1H103JA01D | https://www.marutsu.co.jp/pc/i/2573421/ |
| C16 | 22nF 50V C0G | TDK C2012C0G1H223J125AA | https://www.marutsu.co.jp/pc/i/2705875/ |
| C14 | 47nF 50V X7R | Multicomp Pro MCSH21B473K500CT | https://www.marutsu.co.jp/pc/i/885238/ |
| C21 | 100nF 50V X7R | KEMET C0805C104K5RACTU | https://www.marutsu.co.jp/pc/i/1650186/ |
| C11/C19 | 1µF 50V X7R 1206 | KEMET C1206C105K5RACTU | https://www.marutsu.co.jp/pc/i/2570061/ |

## ファイル
- `VoiceMemory_ESP32_V2_マルツ残部品11種_2026-12-02.xlsx`：候補表＋在庫入力、不足数計算、除外7種、注意事項。
- `VoiceMemory_ESP32_V2_マルツ残部品11種_2026-12-02.csv`：同じ11種類をUTF-8 BOM付CSVで出力。
- Excelは購入前の候補管理用。部品の採用確定や5台分発注を指示するものではない。

## SHA-256
- Excel: `cff14600a92326389ce06853720503bb3610cc0872cfacb8a04dc54fab0502b6`
- CSV: `dcb1cb0f2ded7bec9682a3020c960c69e59d9fd5cb1280e6fe3b77f67013e16f`

回路・PCB・Gerber・既発注仕様は変更なし。抵抗・MLCCの表面印字は製品によって存在しないため、包装ラベルと定数測定で識別すること。
