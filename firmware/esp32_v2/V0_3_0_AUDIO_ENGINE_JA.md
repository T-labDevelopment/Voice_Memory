# v0.3.0-audio-engine — 2026-12-04
基準 Arduino IDE 2.3.11 / Arduino ESP32 Core 3.3.13 / Classic ESP32 16MiB。親コミット 1fb072f6bc8680d38537c07de3c823eddb0fdd74。ハード、GPIO、パーティション、旧CH32、mainは変更しない。

## 実装
- AudioCapture: ADC1 CH4 GPIO32, 32kHz DMA, 4点平均→8kHz unsigned PCM8, DC追従。記録時間は指定1～120秒。STOPはWAKE LOW（検証専用）で中止、既存録音を維持。ADC1 oneshot (GPIO32/38) を先に解放し、収録中は既存診断・USB ADCを呼ばない。
- Storage: 既存の二面バンク、ヘッダとCRCを変更せず prepare/append/finish/abort、openRead/read/closeRead を追加。非アクティブバンクを録音前に4KiBずつ消去し、録音中は1KiB書込みのみ。ヘッダ最後、CRC再読込。書込中の電源断に対して旧バンクを維持する設計。実機確認前。
- IRAM safety: CONFIG_ADC_CONTINUOUS_ISR_IRAM_SAFE が有効なSDKのみ連続Flash書込みを許す。無効なら最大8秒・64kB内部RAMへ録音、ADC停止後に書込。Arduinoの標準配布SDKの当該値は実機ビルドで確認。マクロをスケッチだけで定義してもSDKが再構築されないので行わない。8秒のRAM確保も実機メモリ依存。120秒を保証しない。
- AudioPlayback: GPIO25 DAC DMA, APLL 8kHz, 128byte PCMチャンク、6 DMA descriptor (256 bytes each)。16bit整列はSDK設定に対応。再生前にCRCを照合、末尾無音で排出を試みる。MIC PTTまたはWAKEで中止。停止遅延・末尾・クロック・音切れは要実測。ADCとDACのDMAはI2S0を共有するので同時起動しない。
- ADC pool overflow/driver error/大幅な時間ずれで録音を破棄し有効ヘッダを書かない。全欠落の検出を保証しない。4点平均は試験用でありアンチエイリアス特性・ゲイン・DC校正は実機評価する。
- 既存1秒診断コマンドも保持。操作は同期式で録再中はメインloop・診断が停止する。PTTを有効化する本番では非同期状態機械へ移行必須。Safety.cpp/Inputs.cppは変更なし。GPIO26/33 LOW固定。無線機を物理的に外すこと（手動PTT NCは残る）。

## 検証手順（未実施）
シリアル115200、改行付き。help, info, rec1 1, play1, rec1 8, play1。rec1 120 はIRAM対応SDKの場合のみ受付。M1～M4はrec1～rec4/play1～play4。recは対象スロット上書き操作。WAKE中止、再生中MIC PTT、電源断、再起動後CRC、8/30/60/120秒の実時間と波形を検証。録音前のバンク消去に時間がかかる。録音中にPCから停止コマンドは受けない。120秒収録時960000byte。録音未開始/中止/失敗をSAVEDとして表示しない。
実コンパイル、実機試験、SDK設定確認は未実施。ブロッキング操作は検証専用で本番制御には直接使用しない。PTT・リレー動作、物理ボタン録音操作、ループ、TFT、電源管理は未実装。
参考: https://docs.espressif.com/projects/esp-idf/en/v5.5.6/esp32/api-reference/peripherals/adc_continuous.html
https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32/api-reference/peripherals/dac.html
https://docs.espressif.com/projects/arduino-esp32/en/latest/faq.html
