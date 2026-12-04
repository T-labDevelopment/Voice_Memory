# v0.4.5-display-rotate-pilot — 2026-12-05 JST
Parent: 672fdd7571e8408845a8392d2cec548535896955

## 初回実機書き込み結果（ユーザー報告・添付写真）
2026-12-05までに初回書き込み成功。写真では書き込み421840 bytes、Hash of data verified、RTS reset、液晶M1 IDLE、EMPTY、USB:ON、TX INHIBITを確認。画面が基板の使用方向に対して180度逆との報告。
実際に使用したCoreのバージョン、ソースのコミット同一性、起動ロゴ表示、録音・再生、PTT、スリープ等は未確認。写真に写るLIMIT 120sは待機時表示であり、120秒録音の実証ではない。

## 修正
Display.cppのtft.setRotation(1)をtft.setRotation(3)に変更。横長240x135座標系を維持し、起動ロゴを含む全画面を180度反転する。Board.hのファームウェア識別子を0.4.5-display-rotate-pilotに更新。
変更前の音声処理、GPIO、Flash領域、PTT、起動ロゴデータ、ライブラリ、Coreバージョン制限解除方針は維持。Arduino IDE 2.3.11、推奨Core 4.0.0。
## 再検証
修正版のコンパイル・書き込み・表示方向は未検証。起動ロゴとIDLE画面が基板シルク印刷と同じ方向になることを実機で確認する。初回書き込み成功の報告を根拠に、他機能は検証済みと扱わない。
