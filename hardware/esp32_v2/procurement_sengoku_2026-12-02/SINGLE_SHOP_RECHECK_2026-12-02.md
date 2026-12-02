# 秋月・千石単店調達再調査 2026-12-02

対象: ESP32 T-Display V2、発注済みPCB 5枚、残11種類70点。除外7定数は従来通り。PCB変更なし。

## 千石
| Ref | 定数 | 型番 | 購入数 | 税込円 | 判定 | URL |
|---|---|---|---:|---:|---|---|
| R18 | 0Ω | RK73Z2ATTD | 10 | 53 | 寸法値適合 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-57HU |
| R13 | 330Ω | RK73B2ATTD331J | 10 | 53 | ±5%要確認 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-57BM |
| R11 | 820Ω | RK73B2ATTD821J | 10 | 53 | ±5%要確認 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-57BX |
| R20/R21 | 2.2kΩ | RK73B2ATTD222J | 10 | 53 | ±5%要確認 | https://www.sengoku.co.jp/mod/sgk_cart/search.php?cid=3329&k3=3&list=4&multi=%E3%83%81%E3%83%83%E3%83%97%E6%8A%B5%E6%8A%97 |
| R9/R16 | 47kΩ | RK73B2ATTD473J | 10 | 53 | ±5%要確認 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-57CK |
| C12 | 4.7nF | GRM2195C1H472JA01D | 10 | 158 | 50V C0G | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-5PLP |
| C15 | 10nF | GRM2195C1H103JA01D | 10 | 158 | 50V C0G | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-5PLR |
| C16 | 22nF | GRM21B5C1H223JA01L | 5 | 160 | 50V C0G | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-5S3S |
| C14 | 47nF | GRM2191X1A473JA01D | 5 | 160 | 10V SL 未承認 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-5PLS |
| C21 | 100nF | GRM21B1X1A104JA01L | 5 | 160 | 10V SL 未承認 | https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-5PLU |
| C11/C19 | 1µF | 未発見 | 0 | — | 1206 MLCC未選定 | https://www.sengoku.co.jp/mod/sgk_cart/search.php?cid=4440 |

寸法定数適合8種741円、未承認2種320円を含め1,061円、送料別。1µF未含。店舗在庫実数は未確認。抵抗±5%の採否は未確定。

## 秋月
| Ref | 定数 | 候補 | 購入可否 |
|---|---|---|---|
| R18 | 0Ω | 111622 | 販売終了 |
| R13 | 330Ω | 未発見 | 0805未確認 |
| R11 | 820Ω | 未発見 | 0805未確認 |
| R20/R21 | 2.2kΩ | 未発見 | 0805未確認 |
| R9/R16 | 47kΩ | 未発見 | 0805未確認 |
| C12 | 4.7nF | 114578 | 販売終了 |
| C15 | 10nF | 115631 GRM21B5C2E103FWAA | 5個200円、在庫あり |
| C16 | 22nF | 未発見 | 0805未確認 |
| C14 | 47nF | 未発見 | 0805未確認 |
| C21 | 100nF | 117576 | 販売終了 |
| C11/C19 | 1µF | 107397 25MU105MA23216 | 25V PMLCAP、10個700円、未承認代替 |

商品URL https://akizukidenshi.com/catalog/g/g115631/ 、https://akizukidenshi.com/catalog/g/g107397/ 、https://akizukidenshi.com/catalog/g/g114578/ 、https://akizukidenshi.com/catalog/g/g117576/ 。秋月の1608(0603インチ)は対象外。両店舗とも単独成立を確認できず。発注、部品採用、PCB変更は未実施。既存資料は保持。
