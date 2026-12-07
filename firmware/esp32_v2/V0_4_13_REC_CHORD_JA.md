# v0.4.13-rec-chord-pilot — 2026-12-08 JST
Parent 7a569ea2669fd37a0eeadc4f3d2b08ac944ae97d. User requests REC held while pressing M1 (same for M2–M4), then speaking.
## 操作
IDLEでRECを押したまま対象M1–M4を押す（押下時に選択確定）。REC SELECTはRECを押している間だけ表示。REC単独押下後に離した場合は選択取消。Mボタンを先に押した状態からRECを押しても録音しない。複数MまたはPowerとの同時操作は拒否。選択後REC/Mボタンは離してよい。REC PREP→REC READYを待ち、マイクPTTを押して発声、PTT解放で保存（既存PTT仕様維持）。PTTを先に押さない。録音選択の押下/解放を再生に転用しないよう全REC/Mキー解放まで消費。M単独の短押し再生・700ms長押しループ、Power停止と3秒スリープ、USBスリープ許容、GPIO35/0サービス操作、Web試聴を維持。録音中のREC再押下またはM押下停止は選択キーをすべて離した後に有効。
## 検証
無線機は接続しない。マイク給電が必要なら適正な給電を確保。初回3–5秒。IN波形、SAVED、ブラウザWAVで確認。ADC IRAM条件による8秒制限は維持。接続ケーブル製作・マイク入力試験環境構築完了はユーザー報告。新しい操作の実機動作、Arduinoビルド、音声は未検証。RecordChord.hの単体テストを追加（実行結果は別途記録）。
