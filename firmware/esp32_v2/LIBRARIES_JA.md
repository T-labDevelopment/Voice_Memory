# VoiceMemory ESP32 V2 — ライブラリ管理情報
2026-12-04 / v0.4.3-splash-pilot

## 固定開発環境
Arduino IDE 2.3.11、Espressif Arduino ESP32 Core 4.0.0（推奨、完全一致強制なし）、Classic ESP32 T-Display、16MiB Flash。旧3.3系も互換性検証対象。実コンパイル未確認。

## 追加ライブラリ（導入順）
| ライブラリ | バージョン | ZIP | サイズ（byte） |
|---|---|---|---:|
| Adafruit BusIO | 1.17.4 | [Adafruit_BusIO-1.17.4.zip](https://downloads.arduino.cc/libraries/github.com/adafruit/Adafruit_BusIO-1.17.4.zip) | 31084 |
| Adafruit GFX Library | 1.12.4 | [Adafruit_GFX_Library-1.12.4.zip](https://downloads.arduino.cc/libraries/github.com/adafruit/Adafruit_GFX_Library-1.12.4.zip) | 356675 |
| Adafruit ST7735 and ST7789 Library | 1.11.0 | [Adafruit_ST7735_and_ST7789_Library-1.11.0.zip](https://downloads.arduino.cc/libraries/github.com/adafruit/Adafruit_ST7735_and_ST7789_Library-1.11.0.zip) | 70001 |

ユーザーが添付した3つのZIPを実際に開き、全エントリCRCと library.properties のバージョンを照合。3件ともPASS。ZIPのSHA-256は [libraries.lock.json](libraries.lock.json) に記録した。公式配布URLは取得先として記録し、今回アップロードされたバイナリと配布元の同一性までは独立検証していない。

## 依存関係
Display.cpp → Adafruit ST7789 → Adafruit GFX → Adafruit BusIO。
ST7735/ST7789の library.properties には Adafruit GFX Library、Adafruit seesaw Library、SD が列挙されている。添付ZIPのソースを点検し、seesaw と SD の直接include はサンプル側にあることを確認した。現行の本体表示処理には追加ライブラリとして指定しない。SDはESP32 Coreにも含まれる。実際の依存解決はArduinoのビルド結果で確認する。

## 手動導入
Arduino IDEを終了し、各ZIPを展開。各ライブラリのルートに library.properties がある状態で、Arduino IDEの環境設定に表示されるスケッチブックの libraries フォルダに置く（通常は Documents/Arduino/libraries）。旧版の同名ライブラリはスケッチブック外へ退避し、二重登録を避ける。IDE再起動後、指定Coreとライブラリで検証する。アップデート時はバージョンとハッシュを再確認する。

## 管理方針
依存情報と取得先、アップロードZIPの実測ハッシュをGitで管理する。外部ライブラリ本体のZIPは今回の情報追記ではコミットしない。既存の Build-Verify.ps1 の指定バージョンは変更しない。ファームウェア、GPIO、パーティション、ハードウェア、旧CH32版は変更なし。mainへの統合なし。

## v0.4.4 更新
Coreとライブラリの指定バージョンは推奨・再現用とし、番号の不一致のみではビルドを拒絶しない。実際のAPI互換性は別途検証する。
