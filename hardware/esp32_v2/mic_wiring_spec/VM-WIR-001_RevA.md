# VM-WIR-001 Rev.A — マイク接続結線解説仕様書
2026-12-07 / 2026-11-25 発注PCB準拠 / 設計資料・実機未検証

PDFはA4縦4ページ、日本語CIDフォント HeiseiKakuGo-W5、ReportLab 4.4.9で生成。全4ページのレンダリング確認済み。
基準仕様: [MIC_ADAPTER_WIRING_2026-12-07.md](../MIC_ADAPTER_WIRING_2026-12-07.md) (b7e5b20)。回路・PCB変更なし。

## 結線表（A/B両変換ケーブル共通、接点番号基準）
| VM J1/J2 | ICOM IC-7300 | YAESU FT-857D/FTDX10 | 用途 |
|---|---|---|---|
|1|7|4|MIC GND|
|2|1|5|MIC AUDIO|
|3|5|6|PTT|
|4|6|7|PTT GND|
|5|3|2|UP/DOWN またはUP|
|6|NC|1|DOWN|
|7|NC|8|FAST（独立直通線）|
|8|2|3|DC PASS|

ICOM 4 SQL/8 AFは両端NC。Aは丸型8Pメス→VM用8P8Cオス、BはVM用8P8Cオス→丸型8Pオス。YAESUのAは8P8Cメス→VM用8P8Cオス、BはVM用8P8Cオス→8P8Cオス（専用変換配線）。ケーブルの端子番号は部品刻印・データシート・導通で確定する。無変換ストレートケーブル禁止。R18でPIN1/4は共通化。PIN5〜8は独立直通線。VMは別途給電する。
IC-7300 MIC入力600Ω、+8V最大10mA。UPはGND短絡、DOWNは470Ω経由。HM-219のMIC線バイアス消失による録音不成立の可能性は要実機検証。+8V直接接続禁止。
FT-857D通常マイク使用時メニュー059 MIC SEL=NOR。RMT/CAT未検証。FTDX10の対応も個別に記載。他機種は個別照合。

## 検査項目
- A/B単体で全線の接続先と短絡、DC・NC絶縁を検査
- 電源OFF・待機時の音声とPTTの通過
- 録音待機・録音中に無線機が送信しないこと
- 録音レベル、バイアス、歪み
- 低出力・ダミーロードによる再生・自動PTT
- 手動PTT割込み、再生停止、自動PTT解除
- 停止・復帰時のPTT解除・誤送信・発熱確認
- GND共通化の電流経路・ノイズ確認

## 参照資料
- IC-7300 Basic Manual 12-2: https://www.icomeurope.com/wp-content/uploads/2023/04/IC-7300_ENG_IM_Basic_9.pdf#page=73
- FT-857D取扱説明書 p13、メニュー059: https://www.yaesu.com/jp/manuals/yaesu_m/FT-857D_J.pdf#page=15
- FTDX10 Operation Manual p10: https://www.yaesu.com/Files/4CB893D7-1018-01AF-FA97E9E9AD48B50C/FTDX10_OM_ENG_EH076H202_2307A-LS-1.pdf#page=12
- HM-219 Schematic (2018) mirror: https://elsinga.net/downloads/ic7300/Mods/HM-219%20Schematic.pdf
メーカー説明書はテキスト照合（ページ画像取得失敗）、HM-219回路図は画像確認。実機検証は未実施。

## 配布ファイルの識別
- VoiceMemory_Mic_Wiring_RevA.pdf SHA256: 575077511ebdd8bbf148ed5642f98b8eab719b24bfa9a7c20dce8bc9f0326022
- VoiceMemory_Mic_Wiring_RevA.py SHA256: 7dc3b9b2691bb7d4a537a3c5441de8c060373a49d73da3f7b39f63f4eb31eb12

配布ファイル本体はチャットから提供。Gitには本書の内容と識別情報を記録し、配布ファイル実体のpushは未実施。mainへの統合なし。
