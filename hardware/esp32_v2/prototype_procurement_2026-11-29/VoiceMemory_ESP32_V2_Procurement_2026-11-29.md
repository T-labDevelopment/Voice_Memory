# VoiceMemory ESP32 V2 — 試作部品調達計画

**名称運用**：新しいESP32 T-Display 16MiB版を **ESP32 V2** とする。既存Git上の **CH32V003 v2**（旧製造承認版）は上書きしない。

- **設計正本**：`VoiceMemory_TDisplay-2026-11-25_003943.zip` 内の `VoiceMemory_TDisplay.kicad_pcb` を直接解析。
- **発注済みPCB**：5枚、2層、厚1.2mm。製造データは `PCB(2).zip`。
- **実装対象**：52フットプリント（M4取付穴4個を除いて48実装部品）、27種類の定数・フットプリント組合せ。
- **調達単位**：最初の1枚を実装して評価。予備を含む5枚分の案もExcel内に作成。電池・ケーブル・スペーサは基板BOMとは別管理。

## 主要調達先（価格は調査時点、在庫・送料変動あり）

| 品目 | 部品位置 | 1台分 | 5台分 | 調達候補 | 状況 |
|---|---|---:|---:|---|---|
| TDisplay_ESP32_16MiB | MOD1 | 1 | 5 | AliExpress/TENSTAR 1005006860890245 | 要確認 |
| RJ45_8P8C | J1,J2 | 2 | 10 | 未確定  | 要適合品特定 |
| MCP6002-I/P | U4 | 1 | 5 | マルツ 2708698 | 在庫要確認 |
| TLP592A(F) | U3 | 1 | 5 | 秋月電子 116316 | 販売品確認 |
| AZ8462-3 | K1 | 1 | 5 | 秋月電子 118012 | 販売品確認 |
| TVGP01-G73BB(12mm) | SW1,SW2,SW3,SW4,SW5,SW6 | 6 | 30 | 秋月電子 112226 | 形状要照合 |
| 1N4148 | D1 | 1 | 5 | 秋月電子 116985 | 販売品確認 |
| 2SC1815 | Q1,Q2 | 2 | 10 | 秋月電子 117089 | 販売品確認 |
| 10k | RV2 | 1 | 5 | マルツ 60903 | 形状要照合 |

## 重要な実装照合事項

1. **J1/J2（RJ45）最優先**：カスタムフットプリントは8信号穴φ0.9mm、1.02mm間隔、2列の間隔1.78mm。位置決め穴はφ3.20mm×2、中心距離12.70mm。秋月7810-8P8Cは公開されている別フットプリント上の固定穴14.8mm、信号列2.54mmで、現設計への無条件流用は不可。実際の型番と機械図一致を必須とする。
2. **MOD1**：TENSTAR初代Classic T-Display ESP32 16MB版と24ピン配置、ヘッダー挿入方向、電池側のコネクタ／極性を実物で確認。S3は不可。
3. **U4**：指定品MCP6002-I/Pはマルツに掲載あり。ただし店頭在庫なし表示。MCP6002-E/Pは別品で、秋月は入荷未定表示のため自動置換しない。
4. **Q1/Q2**：TO-92のE/C/B配列は購入品のデータシートとKiCadパッド番号を照合する。
5. **RV2とSW1～SW6**：RM-065縦型と12mmスイッチの端子寸法・方向を、ハンダ前に現物で合わせる。
6. **D1**：基板はSOD-123。リード付き1N4148を買わず、SOD-123の1N4148Wを候補とする。
7. **C11/C19**：1206（3216メートル法）、その他MLCCは0805（2012メートル法）。100µF C23だけD5mm/ピッチ2.00mmのTHT。

## 使用範囲と未検証

- 価格がWebで確認できた商品だけExcelに単価を登録。未特定部品を0円として総額確定とは扱わない。
- 在庫・型番・適合・電池仕様は注文直前に再確認。特にRJ45が確定するまで「部材全品確保可能」とは判断しない。
- この資料でKiCad回路／PCB／Gerberの設計変更は行わない。

## 調達元URL

- 1005006860890245 TENSTAR T-Display ESP32-D0WD / CH9102 / 16MB：https://www.aliexpress.com/item/1005006860890245.html
- 2708698 Microchip MCP6002-I/P PDIP8：https://www.marutsu.co.jp/pc/i/2708698/
- 116316 Toshiba TLP592A(F) DIP6（10個入）：https://akizukidenshi.com/catalog/g/g116316/
- 118012 Zettler AZ8462-3 3V 2回路C接点：https://akizukidenshi.com/catalog/g/g118012/
- 112226 TVGP01-G73BB（キャップなし、12mm）：https://akizukidenshi.com/catalog/g/g112226/
- 116985 1N4148W SOD-123（40個入）：https://akizukidenshi.com/catalog/g/g116985/
- 117089 JCET 2SC1815 TO-92（20個入）：https://akizukidenshi.com/catalog/g/g117089/
- 60903 RM-065-103 10kΩ 縦型：https://www.marutsu.co.jp/pc/i/60903/
- 110271 ルビコン 16PX100MEFC5X11 (径5mm,ピッチ2mm)：https://akizukidenshi.com/catalog/g/g110271/

- RJ45 7810-8P8C比較フットプリント：https://github.com/KUT-KiCad/KUT_Connector.pretty/blob/master/7810-8P8C.kicad_mod
- TENSTAR識別情報：https://manuals.plus/ae/1005006860890245
