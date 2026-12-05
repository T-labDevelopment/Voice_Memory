# v0.4.10-power-pilot — 2026-12-05 JST
Parent 8a9fd679fc977cba79b7ce7c39da83c2aae2227c.
## 実機報告
ユーザーにより表示方向および画面ちらつきの解消を確認。起動ロゴ・基本ボタン認識は過去に確認済み。個別の設定保存・Web試聴・録音・PTT・スリープ電流は未検証。これまで確認済みのUI描画と本体ボタン特殊操作を変更しない。
## 電源検証版
基板監査 CSV (hardware/kicad/voicememory_tdisplay/preorder_pin_verified_2026-11-24/MODULE_PINMAP_AUDIT_2026-11-24.csv at c38ac5d808fb84ec0fbdc667f2e42a59ea5824c3) の GPIO36 SW_WAKE_N / GPIO38 USB_SENSE_ADC / GPIO26 AUTO_PTT_EN / GPIO33 RELAY_EN を維持。
USB未接続の安定判定、IDLE、マイクPTTなし、Worker停止、PTTとリレーOFF、全操作キー解放、設定保存成功が条件。Power短押し後解放でDeep Sleep。USB接続時は SLEEP BLOCKED: USB、PTT時は SLEEP BLOCKED: MIC PTT、USB判定不明時は SLEEP BLOCKED: USB ?。録音/再生中のPower操作は従来通り停止、保存中は無視。自動スリープは追加しない。
直前にUSB ADCを再読し、USB新規接続/不明やWAKE/PTTの変化を検査。GPIO26/33/4のLOWをgpio_hold_enとgpio_deep_sleep_hold_enで保持する。EXT0 GPIO36 LOWで起床。起床後は出力LOWを設定してから保持解除、rtc_gpio_deinitでWAKEをデジタルへ復帰。通常の起動ロゴ、設定読込、TX INHIBITから再開。シリアルに起床原因を出力。既存録音Flash領域、Web音声検証、波形、PTTの許可条件は変更なし。GPIO36は外部プルアップ前提。
## 実機チェック
無線機を外して検証。USBとは独立した通常電源が必要。USBだけで動作中に抜けば電源断になるため不可。通常電源でUSBを外し、USB:OFF安定後Powerを短押し・解放。画面消灯、電流低下、GPIO26/33 LOWを確認。Power再押下でロゴ→IDLE、起床後も録音内容と選択状態が保持されるか確認。3回以上反復。USB接続中はスリープ拒否。録音・再生・保存時の操作も個別検証。NC接点によるマイクPTTパススルーはハードウェア上残るため自動PTT LOWだけでは送信禁止を意味しない。
消灯だけではDeep Sleep成立の証明にならない。装置全体の電流は実測。TFTコントローラ本体・電源IC・外部回路を完全遮断しない。USB電圧閾値は現行1000/1800mV維持、実測校正未了。GPIO保持と復帰、Arduino Core 4.0.0/3.3.xの実ビルド、実機電流は未検証。
## Sources
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/sleep_modes.html
https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html
