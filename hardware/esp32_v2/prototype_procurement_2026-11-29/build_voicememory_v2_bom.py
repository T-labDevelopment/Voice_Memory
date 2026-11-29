from __future__ import annotations
import os, re, csv, json, math, zipfile, hashlib, collections
from datetime import datetime

ROOT='/mnt/data'
ZIP=os.path.join(ROOT,'VoiceMemory_TDisplay-2026-11-25_003943.zip')
OUT=os.path.join(ROOT,'VoiceMemory_ESP32_V2_Prototype_Procurement_2026-11-29.xlsx')
CSV=os.path.join(ROOT,'VoiceMemory_ESP32_V2_BOM_2026-11-29.csv')
DOC=os.path.join(ROOT,'VoiceMemory_ESP32_V2_Procurement_2026-11-29.md')

with zipfile.ZipFile(ZIP) as z:
 pcb=z.read('VoiceMemory_TDisplay.kicad_pcb').decode('utf-8-sig')
lines=pcb.splitlines()
entries=[]
for i,line in enumerate(lines):
 if line.startswith('\t(footprint '):
  raw=line.split('"',2)[1]
  sub='\n'.join(lines[i:i+100])
  ref=re.search(r'\(property "Reference" "([^"]+)"',sub)
  val=re.search(r'\(property "Value" "([^"]+)"',sub)
  if not ref or not val:raise ValueError('unparsed footprint line '+str(i))
  entries.append({'ref':ref.group(1),'value':val.group(1),'footprint':raw})
assert len(entries)==52, len(entries)
assert sum(e['ref']=='REF**' for e in entries)==4

fp_type=lambda f: '抵抗' if f.startswith('Resistor_') else 'コンデンサ' if f.startswith('Capacitor_') else 'タクトSW' if 'SW_PUSH' in f else 'RJ45' if 'RJ45' in f else 'MCU' if 'TTGO-' in f else 'トランジスタ' if f.startswith('Package_TO_') else '半固定抵抗' if f.startswith('Potentiometer_') else 'フォトMOS' if 'DIP-6' in f else 'オペアンプ' if 'DIP-8' in f else 'リレー' if 'Relay_' in f else 'ダイオード' if 'Diode_' in f else 'その他'

groups=collections.defaultdict(list)
for e in entries:
 if e['ref']=='REF**':continue
 kind=fp_type(e['footprint'])
 normalized=('TVGP01-G73BB(12mm)' if kind=='タクトSW' else 'RJ45_8P8C' if kind=='RJ45' else e['value'])
 key=(kind,normalized,e['footprint'])
 groups[key].append(e['ref'])
def ref_sort(ref):
 m=re.match(r'([A-Z]+)(\d+)',ref)
 return ((m.group(1),int(m.group(2))) if m else (ref,0))

# Seller data is current web research, NEVER assume uncertain footprint compatibility.
base={
('MCU','TDisplay_ESP32_16MiB'):{'vendor':'AliExpress/TENSTAR','code':'1005006860890245','product':'TENSTAR T-Display ESP32-D0WD / CH9102 / 16MB','pack':1,'cost':None,'url':'https://www.aliexpress.com/item/1005006860890245.html','status':'要確認','note':'初代T-Display互換24pin/搭載16MB/基板電池端子極性を入手実物で確認。S3版は不可','extra':0},
('リレー','AZ8462-3'):{'vendor':'秋月電子','code':'118012','product':'Zettler AZ8462-3 3V 2回路C接点','pack':1,'cost':180,'url':'https://akizukidenshi.com/catalog/g/g118012/','status':'販売品確認','note':'秋月で在庫あり、在庫限り表示あり。3Vコイルを3V3供給で動かす設計のため温度・通電条件を実測','extra':1},
('フォトMOS','TLP592A(F)'):{'vendor':'秋月電子','code':'116316','product':'Toshiba TLP592A(F) DIP6（10個入）','pack':10,'cost':600,'url':'https://akizukidenshi.com/catalog/g/g116316/','status':'販売品確認','note':'ピン1/2 LED、4/6接点、3/5未接続。10個単位販売','extra':1},
('オペアンプ','MCP6002-I/P'):{'vendor':'マルツ','code':'2708698','product':'Microchip MCP6002-I/P PDIP8','pack':1,'cost':None,'url':'https://www.marutsu.co.jp/pc/i/2708698/','status':'在庫要確認','note':'店頭在庫なしと表示、取寄せ可否・価格は要照会。秋月MCP6002-E/P(130011)は同系統DIP8だが現在入荷未定','extra':1},
('トランジスタ','2SC1815'):{'vendor':'秋月電子','code':'117089','product':'JCET 2SC1815 TO-92（20個入）','pack':20,'cost':100,'url':'https://akizukidenshi.com/catalog/g/g117089/','status':'販売品確認','note':'メーカーごとにE/C/B端子順が違う可能性。基板のTO-92_Inlineパッド番号と実品照合','extra':2},
('ダイオード','1N4148'):{'vendor':'秋月電子','code':'116985','product':'1N4148W SOD-123（40個入）','pack':40,'cost':160,'url':'https://akizukidenshi.com/catalog/g/g116985/','status':'販売品確認','note':'回路値は1N4148だがフットプリントはSOD-123。THT品1N4148は使用不可。方向に注意','extra':2},
('タクトSW','REC_ARM'):{'vendor':'秋月電子','code':'112226','product':'TVGP01-G73BB（キャップなし、12mm）','pack':1,'cost':20,'url':'https://akizukidenshi.com/catalog/g/g112226/','status':'形状要照合','note':'12.5×5.0mmの4脚配列・高さを現品で照合。キャップ付き黒109826は30円','extra':2},
('半固定抵抗','10k'):{'vendor':'マルツ','code':'60903','product':'RM-065-103 10kΩ 縦型','pack':1,'cost':43,'url':'https://www.marutsu.co.jp/pc/i/60903/','status':'形状要照合','note':'Runtron RM-065_Verticalフットプリントの3端子位置を現品と照合','extra':1},
('RJ45','MIC_IN'):{'vendor':'未確定','code':'','product':'RJ45 8P8C THT（指定寸法優先）','pack':1,'cost':None,'url':'','status':'要適合品特定','note':'信号端子1.02mm間隔/千鳥1.78mm、位置決め穴φ3.20mm・中心距離12.70mm。秋月7810-8P8Cは別穴配置のため未承認','extra':1},
('コンデンサ','100uF/16V'):{'vendor':'秋月電子','code':'110271','product':'ルビコン 16PX100MEFC5X11 (径5mm,ピッチ2mm)','pack':1,'cost':10,'url':'https://akizukidenshi.com/catalog/g/g110271/','status':'販売品確認','note':'極性、径5mm、ピッチ2.0mm、105°Cを確認','extra':2},
}

R_VALUES=['0','330','820','1k','2.2k','4.7k','10k','22k','47k','100k']
CAP_VALUES=['4.7nF','10nF','22nF','47nF','100nF','1uF','10uF']

def mapped(kind,value,ref):
 v=base.get((kind,value))
 if kind=='タクトSW':v=base.get(('タクトSW','REC_ARM'))
 if kind=='RJ45':v=base.get(('RJ45','MIC_IN'))
 if v:return v.copy()
 if kind=='抵抗':return dict(vendor='秋月/千石（未特定）',code='',product=f'{value} チップ抵抗 2012(0805), 1/8W以上',pack=1,cost=None,url='https://akizukidenshi.com/catalog/c/cchipreg/',status='型番選定待ち',note='必ず2012(0805)で調達。1608(0603)は寸法不適合。0Ωは0Ωチップジャンパ',extra=3)
 if kind=='コンデンサ':
  fp='3216(1206)' if value=='1uF' else '2012(0805)'
  s='10uFはDCバイアス・容量低下を確認' if value=='10uF' else 'X7R/X5R、耐圧10V以上を目安。容量精度/温特を選択'
  return dict(vendor='秋月/千石（未特定）',code='',product=f'{value} MLCC {fp}',pack=1,cost=None,url='https://akizukidenshi.com/catalog/c/ccapacitr/',status='型番選定待ち',note=s,extra=3)
 raise ValueError((kind,value))

rows=[]
for (kind,value,fp),refs in groups.items():
 refs=sorted(refs,key=ref_sort)
 x=mapped(kind,value,refs[0]);count=len(refs)
 if kind=='抵抗' and value=='10k':assert 'RV2' not in refs
 if kind=='MCU':order=0
 elif kind=='RJ45':order=1
 elif kind in ('リレー','フォトMOS','オペアンプ'):order=2
 elif kind in ('タクトSW','半固定抵抗','トランジスタ','ダイオード'):order=3
 elif kind=='コンデンサ':order=4
 else:order=5
 priority='必須・要照合' if x['status'] in ('要確認','要適合品特定','形状要照合','在庫要確認') else '必須'
 rows.append(dict(category=kind,value=value,footprint=fp,refs=','.join(refs),per_unit=count,
                  vendor=x['vendor'],code=x['code'],product=x['product'],pack=x['pack'],cost=x['cost'],url=x['url'],status=x['status'],note=x['note'],spare=x['extra'],priority=priority,order=order))
rows.sort(key=lambda r:(r['order'],r['category'],r['value']))
assert sum(r['per_unit'] for r in rows)==48
assert len(rows)==27, len(rows)

extras=[
('PCB製造済み','ESP32 V2基板 FR-4 1.2mm 青 2層','5枚発注済み、すでに調達した基板として扱う',0,5,'既発注（JLCPCB）','PCB(2).zip','済','発注時板厚1.2mm。表計算の電子部品原価には含めない',''),
('モジュール搭載','2.54mm 1x12ピンヘッダ×2列','TENSTAR同梱品に不足する場合のみ',2,10,'秋月電子','汎用 1x40を切断','要確認','丸ピン/角ピンの基板穴径0.762mmとリード寸法を合わせる','https://akizukidenshi.com/catalog/c/cpinheade/'),
('試作治具','2.54mm 1x12ピンソケット×2列','抜き差し評価する場合。高さに注意',2,10,'秋月電子','110101','任意','直付けなら不要','https://akizukidenshi.com/catalog/c/cpinsocke/'),
('電源','USB-C給電ケーブル','初期通電・プログラム用',1,1,'手持ち/一般品','','必要','T-DisplayはUSB-C。5V供給のUSBポートを使用',''),
('電源','保護回路付き 1S Li-ion/LiPo 3.7V','Deep Sleepおよびバッテリー動作の確認用',1,1,'未確定','','要確認','実物の電池端子・極性と充電回路の仕様確認後に選定。AA×3をつながない',''),
('動作確認','無線機・マイク変換ケーブル RJ45 8P8C','メーカー別ピン変換;本体基板はRJ45 J1/J2',2,2,'既存/製作','','要確認','無線機へ接続する前にピン番号とPTT電圧を確認',''),
('機械部品','M4ねじ・ナット・絶縁スペーサ','基板4隅の取付穴用',4,20,'秋月/千石/汎用品','','任意','長さは実装高さ・筐体仕様による',''),
]

with open(CSV,'w',encoding='utf-8-sig',newline='') as f:
 w=csv.writer(f)
 w.writerow(['分類','回路定数','参照番号','フットプリント','1台必要数','5台必要数','予備数_1台','予備数_5台','推奨店舗','販売コード','調達候補','最小包装入数','確認済み包装価格円','確認状況','出典URL','注意点'])
 for r in rows:w.writerow([r['category'],r['value'],r['refs'],r['footprint'],r['per_unit'],r['per_unit']*5,1 if r['spare'] else 0,r['spare'],r['vendor'],r['code'],r['product'],r['pack'],r['cost'] if r['cost'] is not None else '',r['status'],r['url'],r['note']])

known=[r for r in rows if r['cost'] is not None]
with open(DOC,'w',encoding='utf-8') as f:
 f.write('''# VoiceMemory ESP32 V2 — 試作部品調達計画\n\n''')
 f.write('''**名称運用**：新しいESP32 T-Display 16MiB版を **ESP32 V2** とする。既存Git上の **CH32V003 v2**（旧製造承認版）は上書きしない。\n\n''')
 f.write('''- **設計正本**：`VoiceMemory_TDisplay-2026-11-25_003943.zip` 内の `VoiceMemory_TDisplay.kicad_pcb` を直接解析。\n''')
 f.write('''- **発注済みPCB**：5枚、2層、厚1.2mm。製造データは `PCB(2).zip`。\n''')
 f.write(f'''- **実装対象**：{len(entries)}フットプリント（M4取付穴4個を除いて48実装部品）、{len(rows)}種類の定数・フットプリント組合せ。\n''')
 f.write('''- **調達単位**：最初の1枚を実装して評価。予備を含む5枚分の案もExcel内に作成。電池・ケーブル・スペーサは基板BOMとは別管理。\n\n''')
 f.write('''## 主要調達先（価格は調査時点、在庫・送料変動あり）\n\n''')
 f.write('''| 品目 | 部品位置 | 1台分 | 5台分 | 調達候補 | 状況 |\n|---|---|---:|---:|---|---|\n''')
 for r in rows:
  if r['category'] not in ('MCU','リレー','フォトMOS','オペアンプ','トランジスタ','ダイオード','タクトSW','RJ45','半固定抵抗'): continue
  f.write(f"| {r['value']} | {r['refs']} | {r['per_unit']} | {r['per_unit']*5} | {r['vendor']} {r['code']} | {r['status']} |\n")
 f.write('''\n## 重要な実装照合事項\n\n''')
 f.write('''1. **J1/J2（RJ45）最優先**：カスタムフットプリントは8信号穴φ0.9mm、1.02mm間隔、2列の間隔1.78mm。位置決め穴はφ3.20mm×2、中心距離12.70mm。秋月7810-8P8Cは公開されている別フットプリント上の固定穴14.8mm、信号列2.54mmで、現設計への無条件流用は不可。実際の型番と機械図一致を必須とする。\n''')
 f.write('''2. **MOD1**：TENSTAR初代Classic T-Display ESP32 16MB版と24ピン配置、ヘッダー挿入方向、電池側のコネクタ／極性を実物で確認。S3は不可。\n''')
 f.write('''3. **U4**：指定品MCP6002-I/Pはマルツに掲載あり。ただし店頭在庫なし表示。MCP6002-E/Pは別品で、秋月は入荷未定表示のため自動置換しない。\n''')
 f.write('''4. **Q1/Q2**：TO-92のE/C/B配列は購入品のデータシートとKiCadパッド番号を照合する。\n''')
 f.write('''5. **RV2とSW1～SW6**：RM-065縦型と12mmスイッチの端子寸法・方向を、ハンダ前に現物で合わせる。\n''')
 f.write('''6. **D1**：基板はSOD-123。リード付き1N4148を買わず、SOD-123の1N4148Wを候補とする。\n''')
 f.write('''7. **C11/C19**：1206（3216メートル法）、その他MLCCは0805（2012メートル法）。100µF C23だけD5mm/ピッチ2.00mmのTHT。\n\n''')
 f.write('''## 使用範囲と未検証\n\n''')
 f.write('''- 価格がWebで確認できた商品だけExcelに単価を登録。未特定部品を0円として総額確定とは扱わない。\n''')
 f.write('''- 在庫・型番・適合・電池仕様は注文直前に再確認。特にRJ45が確定するまで「部材全品確保可能」とは判断しない。\n''')
 f.write('''- この資料でKiCad回路／PCB／Gerberの設計変更は行わない。\n\n''')
 f.write('''## 調達元URL\n\n''')
 for r in rows:
  if r['url'] and r['code']:
   f.write(f"- {r['code']} {r['product']}：{r['url']}\n")
 f.write('''\n- RJ45 7810-8P8C比較フットプリント：https://github.com/KUT-KiCad/KUT_Connector.pretty/blob/master/7810-8P8C.kicad_mod\n''')
 f.write('''- TENSTAR識別情報：https://manuals.plus/ae/1005006860890245\n''')

from artifact_tool import Workbook,SpreadsheetFile
wb=Workbook.create()
setup=wb.worksheets.add('条件・概要')
setup.get_range('A1:H1').merge_cells() if False else None
setup.merge_cells('A1:H1')
setup.get_range('A1').values=[['VoiceMemory ESP32 V2｜試作部品・調達管理']]
setup.get_range('A1:H1').format={'fill':'#12304A','font':{'bold':True,'color':'#FFFFFF','size':18},'row_height':34,'vertical_alignment':'center'}
setup.get_range('A3:C12').values=[
 ['項目','値','備考'],
 ['先行実装台数',1,'はじめに1枚を組立・評価'],
 ['保有PCB枚数',5,'JLCPCB発注済（基板厚1.2mm、青）'],
 ['予定実装台数',5,'最大5枚。条件を変更すると調達数量も更新'],
 ['基板名','VoiceMemory ESP32 V2','旧CH32 v2とは別名・別系列'],
 ['正本ZIP','VoiceMemory_TDisplay-2026-11-25_003943.zip','最新受領設計（PCB抽出元）'],
 ['Gerber','PCB(2).zip','製造用指定データ'],
 ['実装部品数/台',48,'52フットプリント－非実装の取付穴4'],
 ['BOMグループ数',len(rows),'定数×フットプリント単位で集約'],
 ['確認日','2026-11-29','在庫・値段は購入時に再確認']]
setup.get_range('A3:C3').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'},'row_height':23}
setup.get_range('B4:B6').format={'fill':'#E4F2EA','font':{'bold':True,'color':'#185E42'}}
setup.get_range('A4:A12').format.column_width=23
setup.get_range('B4:B12').format.column_width=44
setup.get_range('C4:C12').format.column_width=50
setup.merge_cells('A14:H14')
setup.get_range('A14').values=[['調達判断：RJ45の適合型番とMCP6002入手経路を確定してから全部品を発注']]
setup.get_range('A14:H14').format={'fill':'#FFF1D6','font':{'bold':True,'color':'#7B4D0F'},'row_height':27}
setup.get_range('A16:H19').values=[
 ['注意点','内容','','','','','',''],
 ['優先','1台先行試作を基準とし、5枚全数実装を一斉発注しない','','','','','',''],
 ['原価','価格未確認の行は空欄。下記推定価格は「確認済み品のみ」の合計','','','','','',''],
 ['変更管理','KiCad・Gerberは一切変更せず、部品調達情報のみ管理','','','','','',''],
]
setup.get_range('A16:A16').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'}}
setup.get_range('B17:B19').format.column_width=80

bom=wb.worksheets.add('PCB部品表')
bom.merge_cells('A1:R1')
bom.get_range('A1').values=[['KiCad PCB正本から抽出｜1台分・5台分・予備と発注予定']]
bom.get_range('A1:R1').format={'fill':'#12304A','font':{'bold':True,'color':'#FFFFFF','size':16},'row_height':32}
bom.merge_cells('A2:R2')
bom.get_range('A2').values=[['価格・型番が未確認の部品は要照合。灰色（未入力）の価格は計算総額に含まれません。']]
bom.get_range('A2:R2').format={'font':{'color':'#6A7683'},'row_height':23}
headers=['分類','定数・値','参照番号','KiCadフットプリント','台数あたり','先行1台必要','5台必要','予備数（5台）','5台推奨数','店舗','販売コード','購入候補・型番','販売包装入数','1包装価格(円)','5台必要包装数','5台価格(円)','確認状況','購入ページURL']
headerrow=5
bom.get_range('A5:R5').values=[headers]
bom.get_range('A5:R5').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'},'wrap_text':True,'row_height':34}
body=[]
for r in rows:
 body.append([r['category'],r['value'],r['refs'],r['footprint'],r['per_unit'],None,None,r['spare'],None,r['vendor'],r['code'],r['product'],r['pack'],r['cost'],None,None,r['status'],r['url']])
start=6;end=start+len(rows)-1
bom.get_range_by_indexes(start-1,0,len(rows),18).values=body
# Fill-down formulas; per-row instead of non-rectangular for reliable Excel serialization.
for idx in range(start,end+1):
 bom.get_range(f'F{idx}').formulas=[[f"=E{idx}*'条件・概要'!$B$4"]]
 bom.get_range(f'G{idx}').formulas=[[f"=E{idx}*'条件・概要'!$B$6"]]
 bom.get_range(f'I{idx}').formulas=[[f"=G{idx}+H{idx}"]]
 bom.get_range(f'O{idx}').formulas=[[f"=IF(OR(M{idx}=\"\",M{idx}=0),\"\",ROUNDUP(I{idx}/M{idx},0))"]]
 bom.get_range(f'P{idx}').formulas=[[f"=IF(OR(O{idx}=\"\",N{idx}=\"\"),\"\",O{idx}*N{idx})"]]
# source citations URLs are plain text columns
bom.get_range(f'E{start}:I{end}').set_number_format('0')
bom.get_range(f'N{start}:P{end}').set_number_format('#,##0')
for col,width in {'A':16,'B':15,'C':29,'D':57,'E':12,'F':13,'G':12,'H':14,'I':14,'J':22,'K':14,'L':48,'M':13,'N':15,'O':16,'P':16,'Q':17,'R':65}.items():
 bom.get_range(f'{col}5:{col}{end}').format.column_width=width
bom.get_range(f'F{start}:I{end}').format.fill='#F0F6FD'
bom.get_range(f'N{start}:N{end}').format.fill='#E4F2EA'
bom.get_range(f'Q{start}:Q{end}').format.fill='#FFF6E7'
bom.get_range(f'A6:R{end}').format.row_height=23
bom.freeze_panes.freeze_rows(5)
# Build one-unit purchase view in parallel; per-sale pack quantities are separate
# from the 5-board purchasing plan. This is the main short-term shopping list.
first=wb.worksheets.add('先行1台の調達')
first.merge_cells('A1:L1')
first.get_range('A1').values=[['先行1台を組むための調達計画｜販売包装に合わせて必要数量を算出']]
first.get_range('A1:L1').format={'fill':'#12304A','font':{'bold':True,'color':'#FFFFFF','size':16},'row_height':32}
first.get_range('A3:L3').values=[['分類','定数','部品参照','1台実装数','予備分','購入必要数','包装入数','必要包装数','価格/包装(円)','確認済み費用(円)','販売コード','調達状況']]
first.get_range('A3:L3').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'},'wrap_text':True,'row_height':34}
first_rows=[]
for r in rows:
 first_rows.append([r['category'],r['value'],r['refs'],None,1 if r['spare'] else 0,None,None,None,None,None,r['code'],r['status']])
first.get_range_by_indexes(3,0,len(rows),12).values=first_rows
for n in range(len(rows)):
 row=4+n;srcrow=6+n
 first.get_range(f'D{row}').formulas=[[f"='PCB部品表'!F{srcrow}"]]
 first.get_range(f'F{row}').formulas=[[f'=D{row}+E{row}']]
 first.get_range(f'G{row}').formulas=[[f"='PCB部品表'!M{srcrow}"]]
 first.get_range(f'H{row}').formulas=[[f'=IF(OR(G{row}="",G{row}=0),"",ROUNDUP(F{row}/G{row},0))']]
 first.get_range(f'I{row}').formulas=[[f"='PCB部品表'!N{srcrow}"]]
 first.get_range(f'J{row}').formulas=[[f'=IF(OR(H{row}="",I{row}=""),"",H{row}*I{row})']]
for col,width in {'A':18,'B':23,'C':31,'D':15,'E':12,'F':15,'G':14,'H':17,'I':19,'J':20,'K':16,'L':19}.items():first.get_range(f'{col}3:{col}{3+len(rows)}').format.column_width=width
first.get_range('E4:E'+str(3+len(rows))).format.fill='#E4F2EA'
first.get_range('D4:J'+str(3+len(rows))).format.row_height=23
first.freeze_panes.freeze_rows(3)
# No table: keep price/qty editable and Excel can filter manually.

# Separate note column across rows in dedicated sheet; do not hide critical caveats.
notes=wb.worksheets.add('照合・注意事項')
notes.get_range('A1:D1').values=[['分類','該当','状況','作業・適合確認事項']]
notes.get_range('A1:D1').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'}}
notes_body=[[r['category'],r['refs'],r['status'],r['note']] for r in rows]
notes.get_range_by_indexes(1,0,len(notes_body),4).values=notes_body
for col,width in {'A':17,'B':26,'C':19,'D':110}.items():notes.get_range(f'{col}1:{col}{len(notes_body)+1}').format.column_width=width
notes.get_range('A2:D'+str(len(notes_body)+1)).format.row_height=29
notes.freeze_panes.freeze_rows(1)

extra=wb.worksheets.add('基板外・治具')
extra.get_range('A1:J1').values=[['区分','名称','目的','1台の目安','5台の目安','調達先','販売型番・品番','状況','注意','出典URL']]
extra.get_range('A1:J1').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'}}
extra.get_range_by_indexes(1,0,len(extras),10).values=[list(t) for t in extras]
for col,width in {'A':19,'B':48,'C':52,'D':15,'E':16,'F':22,'G':30,'H':17,'I':80,'J':62}.items():extra.get_range(f'{col}1:{col}{len(extras)+1}').format.column_width=width
extra.get_range('A2:J'+str(len(extras)+1)).format.row_height=29
extra.freeze_panes.freeze_rows(1)

# Two dashboard subtotals with known prices only and linecount of missing quotations.
setup.get_range('A22:C26').values=[
 ['価格集計（参考）','値','意味'],
 ['5台分価格確認済品のみ',None,'未調査品・モジュール・RJ45等を含まない'],
 ['価格入力済み種類',None,'総額未確定の判定'],
 ['価格未入力種類',None,'価格未入力が0になるまで総原価ではない'],
 ['先行1台価格確認済品のみ',None,'未調査品があるため総額とは異なる'],
]
setup.get_range('A22:C22').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'}}
setup.get_range('B23').formulas=[[f"=SUM('PCB部品表'!P6:P{end})"]]
setup.get_range('B24').formulas=[[f"=COUNT('PCB部品表'!N6:N{end})"]]
setup.get_range('B25').formulas=[[f"=COUNTA('PCB部品表'!A6:A{end})-B24"]]
setup.get_range('B26').formulas=[[f"=SUM('先行1台の調達'!J4:J{3+len(rows)})"]]
setup.get_range('B23').set_number_format('¥#,##0')
setup.get_range('B26').set_number_format('¥#,##0')
setup.get_range('A22:A25').format.column_width=25
setup.get_range('B22:B25').format.column_width=24
setup.get_range('C22:C25').format.column_width=60
# Add header note on source and date.
source=wb.worksheets.add('出典・管理')
source.get_range('A1:C1').values=[['資料','出典URL／ファイル','扱い']]
source.get_range('A1:C1').format={'fill':'#245B78','font':{'bold':True,'color':'#FFFFFF'}}
sources=[
 ('基板正本',os.path.basename(ZIP),'最優先、PCB内Reference/Value/Footprintを直接抽出'),
 ('製造用Gerber','PCB(2).zip','JLCPCB発注・厚さは注文条件1.2mm、KiCad設定値と区別'),
 ('秋月 AZ8462-3','https://akizukidenshi.com/catalog/g/g118012/','販売品・価格確認。現行仕様と照合'),
 ('秋月 TLP592A(F)','https://akizukidenshi.com/catalog/g/g116316/','10個単位販売'),
 ('秋月 2SC1815','https://akizukidenshi.com/catalog/g/g117089/','20個単位販売、ピン配列確認'),
 ('秋月 1N4148W','https://akizukidenshi.com/catalog/g/g116985/','SOD-123パッケージ'),
 ('秋月 12mmスイッチ','https://akizukidenshi.com/catalog/g/g112226/','キャップ無し・要端子寸法照合'),
 ('秋月 100uF16V','https://akizukidenshi.com/catalog/g/g110271/','径5mm ピッチ2mm'),
 ('マルツ MCP6002-I/P','https://www.marutsu.co.jp/pc/i/2708698/','オンライン掲載・店舗在庫なし'),
 ('マルツ RM-065-103','https://www.marutsu.co.jp/pc/i/60903/','半固定抵抗形状照合'),
 ('秋月 RJ45 7810比較','https://akizukidenshi.com/catalog/g/g100159/','現設計の寸法一致が確認できず、発注確定品ではない'),
 ('7810公開KiCadフットプリント','https://github.com/KUT-KiCad/KUT_Connector.pretty/blob/master/7810-8P8C.kicad_mod','J1/J2と固定穴/端子列が異なることを確認'),
 ('TENSTAR識別','https://manuals.plus/ae/1005006860890245','初代ESP32 16MB T-Display互換の識別情報'),
 ('aitendo MLCC','https://www.aitendo.com/product/6984','容量ごとの在庫が異なるため一括採用不可。参考在庫の条件を満たさない場合は除外'),
]
source.get_range_by_indexes(1,0,len(sources),3).values=[list(x) for x in sources]
for col,width in {'A':29,'B':101,'C':90}.items():source.get_range(f'{col}1:{col}{len(sources)+1}').format.column_width=width
source.get_range('A2:C'+str(len(sources)+1)).format.row_height=23
source.freeze_panes.freeze_rows(1)

# Export then verify required cells and workbook structure.
print('SUMMARY',{'pcb_footprints':len(entries),'non_mh':48,'unique_groups':len(rows),'output':OUT})
try:
 print('INSPECT',wb.inspect({'kind':'table','range':'条件・概要!A22:C25','include':'values,formulas','table_max_rows':6,'table_max_cols':3}).ndjson[:1800])
 print('ERRORS',wb.inspect({'kind':'match','search_term':'#REF!|#DIV/0!|#VALUE!|#NAME\\?|#N/A','options':{'use_regex':True,'max_results':10}}).ndjson[:1500])
except Exception as err:print('INSPECTION_WARNING',type(err).__name__,str(err)[:400])
SpreadsheetFile.export_xlsx(wb).save(OUT)
print('OUTPUT',OUT,os.path.getsize(OUT),CSV,os.path.getsize(CSV),DOC,os.path.getsize(DOC))
print('SHA256',hashlib.sha256(open(ZIP,'rb').read()).hexdigest())
