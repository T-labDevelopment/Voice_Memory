# VM-WIR-001 Rev.C — RJ45接点番号図・ADONIS接続追加
2026-12-07。Rev.Bの確定KiCad基準を継承。回路図・PCB・ICOM/YAESU結線に変更なし。
「ADMIS」はアドニス（ADONIS）製マイクの意味と解釈。

## RJ45（8P8C）番号識別
- プラグの金属接点面、ケーブルが下、爪が裏の場合、左から1～8。
- ジャック差込口正面、爪の受けが下の場合、左から1～8。
- 基板の千鳥配置パッド・はんだ面の物理位置とは区別。現物の刻印・導通確認が必要。

## ADONIS丸型8P
| ADONIS pin | VM J1/J2 pin | 機能 |
|---|---|---|
|1|1|E 音声GND|
|2|2|M マイク音声|
|3|3|P PTT|
|4|4|G PTT GND|
|5|5|U UP|
|6|6|D DOWN|
|7|7|C U/Dコモン|
|8|8|B DC給電（条件付）|

A: ADONISマイクの出力端子に嵌合する丸型8PプラグからVM J1用8P8Cオスへ。
B: VM J2用8P8Cオスから純正変換コードが嵌合するADONIS丸型8Pジャックへ。純正機種別変換コードを介して無線機に接続。
マイクを電池/外部電源で動かす場合は原則PIN8をNC（Pシリーズ相当）。無線機給電時はDシリーズ相当として定格電圧・必要電流と供給能力を確認した場合のみPIN8接続。VM本体は別途給電。アンプ内蔵マイクの録音レベル、PTT極性、R18によるGND共通化、歪みは実機検証対象。ICOM抵抗式UP/DOWNは純正変換コード側で処理し、独立UP/DOWN線を短絡しない。

## 参照
- Rev.B: VM-WIR-001_RevB.md / commit 4e1d1f3f9210d0847145bd6e6c3de9a35c7d28cf
- https://www.kingconn.com.tw/en/guide-rj45-connector-pinout
- https://www.adonis.ne.jp/tech_michennkan_code.html
- https://www.adonis.ne.jp/am-308.html
- https://e-sec.jp/code.html

## 配布
A4 6ページ、CID日本語フォント、全ページレンダリング確認。
- PDF SHA256 0d2299c0b3731255887e4f9e89de89de728834011d25cae03f1ad1689ea965e5
- Python source SHA256 54a5adfbeb431393793b6dde6f6f4e294c02dbe96f01fc90b539acbe07e326b0
PDF/Pythonファイル本体のGit pushは未実施。ERC/DRC再実行、実機接続は未実施。main統合なし。
