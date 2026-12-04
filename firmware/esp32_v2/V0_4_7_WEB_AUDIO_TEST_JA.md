# v0.4.7-web-audio-test / 2026-12-05 JST
親コミット 5fabdc951cea0daa251ed4394a6144fcd67aa5df (v0.4.6-waveform-pilot)
## 一時的な検証機能
スマートフォンのブラウザから保存済みM1-M4を試聴・WAV保存する。Bluetoothは採用せず、ESP32のSoftAPを使用。通常起動ではWi-Fiを起動しない。外部ルータ・インターネット・追加アプリ不要。
## 操作
1. 無線機を物理的に外し、通常起動で録音・保存する。
2. RECとM4を押したままUSB再接続またはリセットし、WEB TESTが表示されたら離す。通常起動時は押さない。
3. Wi-Fi設定で VoiceMemory-Test を選択、画面のPW:に続く8桁（毎回変化）を入力。ネット接続なしの警告が出ても接続を維持。
4. Safari/Chromeで http://192.168.4.1/ を手入力。M1-M4を選択し読み込み後ブラウザの再生ボタン。WAV保存も可能（端末依存）。
5. 終了時はボタンを押さずリセット。通常モードに戻る。録音データは消去しない。
## 分離・安全
WebAudioTest.h/.cpp、WebAudioTestConfig.h、TestWav.hに分離。スケッチのsetup/loopで通常Controller/Service/Workerと排他的に分岐。試聴モードは既存StorageのCRC付きReaderのみ。録音・PTT・設定変更・削除APIなし。GPIO26/33をsafetyHoldOffでLOW維持（NC接点の物理マイクPTT経路は遮断しないため無線機を外すこと）。単一Wi-Fiクライアント。WPAパスワードは起動ごとに8桁、HTTP自体は暗号化なし、信頼できる検証環境のみ。通常の波形モニタ・GPIO・Flash形式・120秒/8秒の録音条件は変更しない。
PCM8から8kHz mono PCM16 LE WAVへ無損失の整数拡張。ヘッダ44バイト、1秒16000バイト、120秒最大1920044バイト。512バイト読み込み・1024バイト変換で逐次送信、全録音のESP側RAM展開なし。ブラウザは全体をBlob化し再生するためRange対応不要。アナログ出力の確認ではない。HTTP処理は検証モード内で同期、遅いクライアントで応答遅延の可能性あり。
## 撤回
WebAudioTestConfig.h の VM_WEB_AUDIO_TEST=0 でWi-Fi/WebServerと起動分岐をコンパイル対象から外す。最終版は検証機能・設定・分岐を削除するかこの差分を適切に撤回。履歴は保持。以後の変更を巻き戻さない。通常録音データの領域は同一。
## 検証
Arduino IDE 2.3.11 / Core 4.0.0推奨。Arduino実コンパイル、Flash容量（factory 3MiB）、iOS/Android再生、実機Wi-Fi、PTT安全電圧は未検証。
参考: https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/wifi.html
https://github.com/espressif/arduino-esp32/blob/master/libraries/WebServer/src/WebServer.cpp
