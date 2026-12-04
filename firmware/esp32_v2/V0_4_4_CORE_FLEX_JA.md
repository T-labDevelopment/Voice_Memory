# v0.4.4-core-flex-pilot / 2026-12-04
親コミット: 616a14f4919b43e0413f3ce2a7accb3acc6ac7ef
ユーザー指示: ESP32 Coreを最新正式版に合わせ、バージョン番号の不一致だけでコンパイルを停止しない。
## 現行環境
Arduino IDE 2.3.11（維持）、Espressif Arduino Core 4.0.0（推奨、ESP-IDF 6.1.1）、Classic ESP32 LilyGo T-Display / 16MiB。3.3.x / 4.xを互換性検証対象とする。ライブラリの推奨値は従来のBusIO 1.17.4、GFX 1.12.4、ST7735/ST7789 1.11.0。完全一致を強制しない。
## 差分
- Board.h: 3.3.13完全一致 #error を削除。Classic ESP32限定チェックは維持（誤ったS3等への書込み防止）。将来のCoreもバージョン番号のみでは拒絶しない。
- メイン: 実際のCoreバージョンを115200bps起動ログへ出力。
- Power.cpp: analogReadMilliVoltsの3.x unsigned / 4.x signedの戻り値を型推論で扱い、負値ならUSB状態不明にする。
- Build-Verify.ps1: バージョン不一致は警告に変更、FQBN既定を LilyGo T-Display に合わせ、Core一覧表示。パーティションの照合は維持。
- ADC/DAC/EXT0: 4.0.0移行ガイドとIDF 6.1.1の現行API文書を確認。既存の新式連続ドライバとEXT0を維持。IRAM条件の強制解除なし。
- 起動ロゴ、録音データ領域・形式、PTT監視・初期TX無効、GPIO、その他の機能は維持。旧CH32、ハードウェア、mainは変更しない。
## 未検証
実際のArduino Core 3.3.13 / 4.0.0コンパイル・実機動作はこの変更時点で未実施。バージョン番号による人工的な拒絶を取り除いたもので、すべての版・将来版のAPI互換性を保証しない。特にADC/DAC/FreeRTOS・ライブラリ依存差、IRAM設定（非対応なら8秒RAM制限）、120秒録音、パーティションバイナリ、PTT実機検証は引き続き確認が必要。
## 参照
https://github.com/espressif/arduino-esp32/releases/tag/4.0.0
https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/3.x_to_4.0.html
https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32/api-reference/peripherals/adc/adc_continuous.html
https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32/api-reference/peripherals/dac.html
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/sleep_modes.html
