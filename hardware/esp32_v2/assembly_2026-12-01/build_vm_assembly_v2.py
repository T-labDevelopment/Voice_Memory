# VoiceMemory ESP32 V2 - Assembly BOM derived from actual PCB and 2026-11-29 procurement register.
# Standard library + artifact_tool; no alternate spreadsheet packages.
import csv, zipfile, re, json, pathlib
from collections import Counter
from artifact_tool import Workbook, SpreadsheetFile

BASE=pathlib.Path('/mnt/data')
CSV=BASE/'VoiceMemory_ESP32_V2_BOM_2026-11-29.csv'
ZIP=BASE/'VoiceMemory_TDisplay-2026-11-25_003943.zip'
OUT=BASE/'VoiceMemory_ESP32_V2_組立部品表_在庫照合_2026-12-01.xlsx'
OUT_CSV=BASE/'VoiceMemory_ESP32_V2_組立チェック_2026-12-01.csv'
rows=list(csv.DictReader(open(CSV,encoding='utf-8-sig',newline='')))
with zipfile.ZipFile(ZIP) as z:
    pcb=z.read('VoiceMemory_TDisplay.kicad_pcb').decode('utf-8')

blocks=re.split(r'(?=\n\t\(footprint \"[^\"]+\")',pcb)[1:]
footprints=[]
for block in blocks:
    def g(pat):
        m=re.search(pat,block)
        return m.group(1) if m else ''
    ref=g(r'\(property "Reference" "([^"]+)"')
    value=g(r'\(property "Value" "([^"]+)"')
    fp=g(r'\n\t\(footprint "([^"]+)"')
    lay=g(r'\n\t\t\(layer "([^"]+)"')
    xyz=re.search(r'\n\t\t\(at ([0-9.-]+) ([0-9.-]+)(?: ([0-9.-]+))?\)',block)
    if not xyz: raise ValueError('missing PCB position: '+ref)
    footprints.append({'ref':ref,'value':value,'fp':fp,'lay':lay,'x':float(xyz.group(1)),'y':float(xyz.group(2)),'rot':float(xyz.group(3) or 0)})
assert len(footprints)==52
real=[f for f in footprints if f['ref']!='REF**']
assert len(real)==48 and sum(int(row['1台必要数']) for row in rows)==48
board_by_ref={f['ref']:f for f in real}
assert len(board_by_ref)==48
for r in rows:
    refs=r['参照番号'].split(',')
    assert len(refs)==int(r['1台必要数']),(r['参照番号'],r['1台必要数'])
    for ref in refs:
        assert ref in board_by_ref, ref
        assert board_by_ref[ref]['fp']==r['フットプリント'],(ref,board_by_ref[ref]['fp'],r['フットプリント'])
assert len({v for r in rows for v in r['参照番号'].split(',')})==48

R3={'0':'000 / 0','100k':'104','10k':'103','1k':'102','2.2k':'222','22k':'223','330':'331','4.7k':'472','47k':'473','820':'821'}
R4={'0':'0000 / 0','100k':'1003','10k':'1002','1k':'1001','2.2k':'2201','22k':'2202','330':'3300','4.7k':'4701','47k':'4702','820':'8200'}
C3={'100nF':'104','100uF/16V':'—（電解：100µF/16V表記を優先）','10nF':'103','10uF':'106','1uF':'105','22nF':'223','4.7nF':'472','47nF':'473'}
assert all(r['回路定数'] in (R3 if r['分類']=='抵抗' else C3 if r['分類']=='コンデンサ' else {r['回路定数']:None}) for r in rows)

def code(r):
    if r['分類']=='抵抗': return R3[r['回路定数']],R4[r['回路定数']]
    if r['分類']=='コンデンサ':return C3[r['回路定数']],'—'
    if r['分類']=='半固定抵抗':return '103（型番末尾：RM-065-103）','—'
    return '—','—'

def sz(fp):
    if 'C_0805_' in fp or 'R_0805_' in fp:return '0805 / 2012'
    if 'C_1206_' in fp:return '1206 / 3216'
    if 'DIP-8' in fp:return 'DIP8 / THT'
    if 'DIP-6' in fp:return 'DIP6 / THT'
    if 'TO-92' in fp:return 'TO-92 / THT'
    if 'CP_Radial' in fp:return 'THT φ5 / P2.0'
    if 'RM-065' in fp:return 'RM-065 / THT'
    if 'SOD-123' in fp:return 'SOD-123 / SMD'
    if 'SW_PUSH' in fp:return '12mm / THT'
    if 'RJ45_8P8C' in fp:return 'RJ45 / THT'
    if 'TTGO-T-Display' in fp:return '基板モジュール'
    if 'AZ8462' in fp:return 'DIP8型 / THT'
    return fp

# Note actual PCB values of J and SW differ from procurement candidate labels.
category_order={'抵抗':0,'コンデンサ':1,'ダイオード':2,'トランジスタ':3,'フォトMOS':4,'オペアンプ':5,'半固定抵抗':6,'リレー':7,'RJ45':8,'タクトSW':9,'MCU':10}
rows.sort(key=lambda r:(category_order.get(r['分類'],99),r['回路定数']))

wb=Workbook.create()
cover=wb.worksheets.add('使い方・進捗')
inv=wb.worksheets.add('在庫照合_27種')
asm=wb.worksheets.add('組立チェック_48点')
code_sheet=wb.worksheets.add('数値コード早見')
other=wb.worksheets.add('PCB外の準備品')
NAVY='#15324F';NAVY2='#224561';TEAL='#126A70';INK='#1B2B3A';SLATE='#526276';PALE='#EAF2F6';PALE2='#EFF8F6';WHITE='#FFFFFF';AMBER='#FFF1DB';YELLOW='#FFF9E8';BLUE='#EAF1FE';GRAY='#F0F3F6'

def title(sheet,end,title,subtitle):
    sheet.merge_cells(f'A1:{end}1')
    sheet.get_range('A1').values=[[title]]
    sheet.get_range(f'A1:{end}1').format={'fill':NAVY,'font':{'bold':True,'size':16,'color':WHITE},'row_height':36,'vertical_alignment':'center'}
    sheet.merge_cells(f'A2:{end}2')
    sheet.get_range('A2').values=[[subtitle]]
    sheet.get_range(f'A2:{end}2').format={'fill':PALE,'font':{'size':10,'color':NAVY2},'row_height':27,'vertical_alignment':'center'}

def header(sheet,address):
    sheet.get_range(address).format={'fill':TEAL,'font':{'bold':True,'color':WHITE,'size':10},'row_height':28,'vertical_alignment':'center','wrap_text':True}

def width(sheet,col,v):
    sheet.get_range(col+':'+col).format.column_width=v

# 1) Overview
cover.merge_cells('A1:J1');cover.get_range('A1').values=[['VoiceMemory ESP32 V2｜試作組立・手持ち在庫照合']]
cover.get_range('A1:J1').format={'fill':NAVY,'font':{'bold':True,'size':18,'color':WHITE},'row_height':44}
cover.merge_cells('A2:J2');cover.get_range('A2').values=[['基準：2026-11-25 00:39 KiCad PCB ／ 2026-11-29 BOM ／ 2026-12-01 作成　｜　設計変更なし']]
cover.get_range('A2:J2').format={'fill':PALE,'font':{'color':NAVY2,'size':11},'row_height':26}
cover.get_range('A4:D4').values=[['実装部品','部品分類','PCB製造数','基板厚（発注指定）']]
cover.get_range('A5:D5').values=[[48,27,5,'1.2 mm']]
cover.get_range('A4:D4').format={'fill':TEAL,'font':{'bold':True,'color':WHITE},'row_height':24}
cover.get_range('A5:D5').format={'fill':PALE2,'font':{'bold':True,'size':18,'color':NAVY},'row_height':39,'horizontal_alignment':'center'}
cover.get_range('A8:B8').values=[['組立進捗','件数']]
cover.get_range('A8:B8').format={'fill':NAVY2,'font':{'bold':True,'color':WHITE}}
cover.get_range('A9:A13').values=[['実装済み'],['未着手'],['保留'],['検査合格'],['検査要確認']]
cover.get_range('B9:B13').formulas=[['=COUNTIF(\'組立チェック_48点\'!N5:N52,"実装済")'],['=COUNTIF(\'組立チェック_48点\'!N5:N52,"未着手")'],['=COUNTIF(\'組立チェック_48点\'!N5:N52,"保留")'],['=COUNTIF(\'組立チェック_48点\'!O5:O52,"合格")'],['=COUNTIF(\'組立チェック_48点\'!O5:O52,"要確認")']]
cover.get_range('A15:B15').values=[['在庫を確認した分類行','件数']]
cover.get_range('A15:B15').format={'fill':NAVY2,'font':{'bold':True,'color':WHITE}}
cover.get_range('A16').values=[['手持ち数入力済み']]
cover.get_range('B16').formulas=[['=COUNT(\'在庫照合_27種\'!L5:L31)']]
cover.get_range('A18:J18').merge();cover.get_range('A18').values=[['使い方（青色・薄黄色のセルは入力用です）']]
cover.get_range('A18:J18').format={'fill':NAVY2,'font':{'bold':True,'color':WHITE},'row_height':26}
steps=[
'① 「在庫照合_27種」で抵抗／コンデンサの数値コードとサイズを見ながら手持ち数(L列)を入力。無いことを確認した品目は0、未確認は空欄。',
'② M/N列の不足数は手持ち数を入れると自動計算。先行1台分と全5台分＋予備を別々に表示。',
'③ 「組立チェック_48点」で部品番号ごとに現物照合→実装→極性・接続検査。X/Y座標はKiCad PCBの配置中心(mm)。',
'④ R18(0Ω)のみ基板裏面B.Cu実装。C23電解、D1ダイオード、Q1/Q2、K1、MOD1、J1/J2は極性・向き・ピン配置を要確認。',
'⑤ 「数値コード早見」は読み方の参考で、SMD抵抗・積層セラミックコンデンサの実際の印字を保証しない。',
'⑥ 「PCB外の準備品」は組立資材・コネクタ等の付属品。PCB実装部品48点には算入しない。'
]
for rowno,txt in enumerate(steps,19):
    cover.merge_cells(f'A{rowno}:J{rowno}')
    cover.get_range(f'A{rowno}').values=[[txt]]
    cover.get_range(f'A{rowno}:J{rowno}').format={'row_height':38,'wrap_text':True,'vertical_alignment':'center', 'fill':WHITE if rowno%2 else GRAY}
cover.merge_cells('A27:J27');cover.get_range('A27').values=[['コード上の重要な区別：抵抗「103」＝10kΩ、コンデンサ「103」＝10nF（0.01µF）。同じ表記でも部品種類が異なります。']]
cover.get_range('A27:J27').format={'fill':AMBER,'font':{'bold':True,'color':'#7B4711'},'row_height':37,'wrap_text':True}
cover.merge_cells('A29:J29');cover.get_range('A29').values=[['設計基準：VoiceMemory_TDisplay-2026-11-25_003943.zip　｜　BOM基準：VoiceMemory_ESP32_V2_BOM_2026-11-29.csv']]
cover.get_range('A29:J29').format={'font':{'color':SLATE,'size':10},'row_height':22}
for col,w in [('A',31),('B',16),('C',19),('D',25),('E',18),('F',18),('G',18),('H',18),('I',17),('J',17)]:width(cover,col,w)

# 2) Inventory table
inv_title='在庫照合・調達管理｜部品27種類'
title(inv,'S',inv_title,'手持ちが未確認ならL列を空欄、無いことが確定なら0を入力。M/N列は予備を含む不足数量。数値コードは参考表記。')
headers=['No','分類','定数／仕様','3桁コード参考','4桁コード参考','実装Ref','実装サイズ','1台必要','5台必要','1台予備','5台予備','手持ち数【入力】','1台不足【計算】','5台不足【計算】','調達状況【入力】','店舗候補','販売型番／商品コード','注意事項','情報源URL']
inv.get_range('A4:S4').values=[headers];header(inv,'A4:S4')
inv_data=[]
for i,r in enumerate(rows,1):
    cd3,cd4=code(r)
    inv_data.append([i,r['分類'],r['回路定数'],cd3,cd4,r['参照番号'],sz(r['フットプリント']),int(r['1台必要数']),int(r['5台必要数']),int(r['予備数_1台']),int(r['予備数_5台']),None,None,None,'未確認',r['推奨店舗'],((r['調達候補'] or '')+((' / '+r['販売コード']) if r['販売コード'] else '')),r['注意点'],r['出典URL']])
end=4+len(inv_data)
inv.get_range(f'A5:S{end}').values=inv_data
inv.get_range('M5').formulas=[['=IF(L5="","",MAX(0,H5+J5-L5))']]
inv.get_range(f'M5:M{end}').fill_down()
inv.get_range('N5').formulas=[['=IF(L5="","",MAX(0,I5+K5-L5))']]
inv.get_range(f'N5:N{end}').fill_down()
inv.get_range(f'L5:L{end}').format={'fill':YELLOW,'horizontal_alignment':'center'}
inv.get_range(f'O5:O{end}').format={'fill':BLUE,'horizontal_alignment':'center'}
inv.get_range(f'M5:N{end}').format={'fill':PALE2,'horizontal_alignment':'center'}
inv.get_range(f'A5:K{end}').format.row_height=24
inv.get_range(f'P5:S{end}').format.wrap_text=True
inv.get_range(f'O5:O{end}').data_validation={'rule':{'type':'list','values':['未確認','手持ち十分','不足・要購入','発注済','入荷済','要適合確認']}}
try:
    inv.get_range(f'M5:N{end}').conditional_formats.add_cell_is({'operator':'greaterThan','formula':0,'format':{'fill':'#FEE2E2'}})
except Exception as exc: print('Conditional format skipped',exc)
for col,w in [('A',6),('B',13),('C',21),('D',25),('E',19),('F',27),('G',22),('H',11),('I',11),('J',11),('K',11),('L',16),('M',17),('N',17),('O',20),('P',24),('Q',49),('R',66),('S',65)]:width(inv,col,w)
inv.freeze_panes.freeze_rows(4)
try: inv.tables.add(f'A4:S{end}',True,'VMV2_Inventory')
except Exception as exc: print('Inventory table skipped',exc)

# 3) Placement/assembly check: 48 parts
ordered=[]
for r in rows:
    for ref in r['参照番号'].split(','):
        f=board_by_ref[ref]
        d3,d4=code(r)
        notes=[]
        if ref=='R18': notes.append('★裏面・0Ωジャンパ（PTT_GND↔GND_AUD）')
        if ref=='C23': notes.append('極性と16V定格・φ5/P2mmを確認')
        if ref=='D1': notes.append('カソード帯の方向を確認')
        if ref in ('Q1','Q2'): notes.append('E/B/Cの実物端子順を照合')
        if ref in ('J1','J2'): notes.append('固定穴12.70mmピッチ・ピン千鳥配置を照合')
        if ref=='MOD1': notes.append('初代T-Display 24ピン・16MB・給電極性確認')
        if ref in ('K1','U3','U4','RV2'): notes.append('実装向き・ピン1・パッド番号確認')
        if ref.startswith('SW'): notes.append('12mmスイッチ・端子配置確認')
        ordered.append([0,ref,r['分類'],f['value'],r['回路定数'],d3,d4,sz(f['fp']),'裏面 (B.Cu)' if f['lay']=='B.Cu' else '表面 (F.Cu)',f['x'],f['y'],f['rot'],'未確認','未着手','未検査',' / '.join(notes)])
ordered.sort(key=lambda r:(category_order.get(r[2],99),int(re.findall(r'\d+',r[1])[0])))
for n,r in enumerate(ordered,1):r[0]=n
assert len(ordered)==48
with open(OUT_CSV,'w',encoding='utf-8-sig',newline='') as f:
    w=csv.writer(f);w.writerow(['No','Ref','分類','PCB Value','調達仕様','3桁コード参考','4桁コード参考','サイズ','面','X(mm)','Y(mm)','角度','現物照合','実装状況','検査状況','実装注意事項']);w.writerows(ordered)
title(asm,'P','実装チェック｜PCB上の48点を1点ずつ照合','最新KiCad 2026-11-25 00:39基準。座標はPCB原点での部品中心。R18のみ基板裏面。現物のピン配列は必ず確認。')
head=['No','Ref','分類','PCB Value','必要な定数・部品','3桁コード参考','4桁コード参考','サイズ','面','X (mm)','Y (mm)','角度(°)','現物照合【入力】','実装状況【入力】','検査状況【入力】','注意・備考']
asm.get_range('A4:P4').values=[head];header(asm,'A4:P4')
asm.get_range('A5:P52').values=ordered
asm.get_range('J5:K52').set_number_format('0.000')
asm.get_range('M5:O52').format={'fill':YELLOW,'horizontal_alignment':'center'}
asm.get_range('M5:M52').data_validation={'rule':{'type':'list','values':['未確認','OK','要確認','不適合']}}
asm.get_range('N5:N52').data_validation={'rule':{'type':'list','values':['未着手','実装済','保留','不採用']}}
asm.get_range('O5:O52').data_validation={'rule':{'type':'list','values':['未検査','合格','要確認','不合格']}}
asm.get_range('P5:P52').format.wrap_text=True
asm.get_range('A5:P52').format.row_height=24
for col,w in [('A',6),('B',9),('C',14),('D',25),('E',22),('F',24),('G',20),('H',19),('I',17),('J',12),('K',12),('L',11),('M',19),('N',19),('O',19),('P',66)]:width(asm,col,w)
asm.freeze_panes.freeze_rows(4)
try: asm.tables.add('A4:P52',True,'VMV2_Assembly')
except Exception as exc: print('Assembly table skipped',exc)
# Force highlights on the underside only
for ri,r in enumerate(ordered,5):
    if r[1]=='R18':
        asm.get_range(f'B{ri}:I{ri}').format.fill=AMBER
        asm.get_range(f'B{ri}').format.font={'bold':True,'color':'#9C4D13'}

# 4) Code reference
code_items=[r for r in rows if r['分類'] in ('抵抗','コンデンサ','半固定抵抗')]
title(code_sheet,'H','数値コード早見表｜抵抗・コンデンサ','同じ3桁コードでも部品種別により値が異なります。部品袋・テスター・LCR計等で実測、寸法を照合。')
code_head=['分類','定数／容量','3桁参考','4桁参考','計算の考え方','本基板のRef','サイズ','注記']
code_sheet.get_range('A4:H4').values=[code_head];header(code_sheet,'A4:H4')
code_rows=[]
for r in code_items:
    cd3,cd4=code(r)
    if r['分類']=='抵抗':
        info='上2桁×10^(3桁目) Ω' if r['回路定数']!='0' else '0Ωジャンパ（短絡用）'
    elif r['分類']=='コンデンサ':
        info='上2桁×10^(3桁目) pF' if r['回路定数']!='100uF/16V' else '電解は容量＋耐圧の表示を優先'
    else: info='部品型番の末尾103＝10kΩ'
    note='チップ無印字の場合あり。コードが印字される保証なし'
    if r['回路定数']=='100uF/16V':note='有極性。3桁107は換算可能でも本部品の印字とは限らない'
    if r['回路定数'] in ('100k','100nF','10k','10nF','4.7k','4.7nF'):note='抵抗と容量で同じコードになり得る。部品種別で判定'
    code_rows.append([r['分類'],r['回路定数'],cd3,cd4,info,r['参照番号'],sz(r['フットプリント']),note])
last_code=4+len(code_rows)
code_sheet.get_range(f'A5:H{last_code}').values=code_rows
for col,w in [('A',16),('B',18),('C',39),('D',20),('E',35),('F',36),('G',23),('H',68)]:width(code_sheet,col,w)
code_sheet.get_range(f'H5:H{last_code}').format.wrap_text=True
code_sheet.get_range(f'A5:H{last_code}').format.row_height=26
code_sheet.freeze_panes.freeze_rows(4)
code_sheet.merge_cells(f'A{last_code+2}:H{last_code+2}')
code_sheet.get_range(f'A{last_code+2}').values=[['例：抵抗103＝10×10³Ω＝10kΩ ／ 積層コンデンサ103＝10×10³pF＝10,000pF＝10nF']]
code_sheet.get_range(f'A{last_code+2}:H{last_code+2}').format={'fill':AMBER,'font':{'bold':True,'color':'#713F12'},'row_height':29}
code_sheet.merge_cells(f'A{last_code+3}:H{last_code+3}')
code_sheet.get_range(f'A{last_code+3}').values=[['電解C23は「100µF/16V・極性」を優先。R18=0Ωジャンパは「0」「000」等。SMD/MLCCは無印字が一般的で、3桁コードは容量・抵抗値を読むための参考値です。']]
code_sheet.get_range(f'A{last_code+3}:H{last_code+3}').format={'fill':YELLOW,'row_height':36,'wrap_text':True}

# 5) items outside PCB BOM
other_data=[
 ['M4取り付けネジ','4', '20','0','未確認','基板上のM4 4.3mm穴4個に対応。ケースの取付方法に合わせて長さ決定'],
 ['M4スペーサー','4','20','0','未確認','金属／樹脂、取付高さは筐体構造による。1.2mm基板に無理な締付け不可'],
 ['M4ナット／座金','各4','各20','0','未確認','ねじ固定方式による。ケース側ネジ受けなら不要'],
 ['USB-Cケーブル','1','5','0','未確認','T-Displayの書込み・検証用'],
 ['1セルLiPo電池','必要に応じ1','必要に応じ5','0','未確認','バッテリーコネクタ形状・極性・充電回路・安全条件確認後に採用'],
 ['マイク／無線機接続ケーブル','適宜','適宜','0','未確認','機種に応じRJ45の結線とPTT/GND/マイク給電を確認'],
 ['はんだ・フラックス・洗浄剤','適宜','適宜','0','未確認','0805/SOD-123手はんだ向け材料と清掃資材'],
 ['マルチメータ・LCR計','1式','1式','0','未確認','チップ無印字の場合の抵抗・コンデンサ確認。特に10µF/0805は実容量低下に注意']
]
title(other,'F','PCB外の準備品・組立資材','PCB実装部品48点に含めない補助部材です。数量は取付方式・試験構成次第で調整。')
other.get_range('A4:F4').values=[['準備品','1台目の目安','5台の目安','手持ち数【入力】','状態【入力】','備考']];header(other,'A4:F4')
other.get_range('A5:F12').values=other_data
other.get_range('D5:E12').format.fill=YELLOW
other.get_range('E5:E12').data_validation={'rule':{'type':'list','values':['未確認','手持ち','購入予定','調達済','不要']}}
for col,w in [('A',29),('B',20),('C',20),('D',22),('E',19),('F',90)]:width(other,col,w)
other.get_range('F5:F12').format.wrap_text=True
other.get_range('A5:F12').format.row_height=31

# Verify basic source data and outputs
assert sum(int(r['1台必要数']) for r in rows)==48
assert len(rows)==27
print('source footprint counts',Counter(x['lay'] for x in real),'assembly rows',len(ordered),'BOM categories',len(rows))
print('R18',next(r for r in ordered if r[1]=='R18'))
print('inventory inspect',wb.inspect({'kind':'table','range':'在庫照合_27種!A4:N7','include':'values,formulas','table_max_rows':5,'table_max_cols':14}).ndjson[:1200])
try:
    e=wb.inspect({'kind':'match','search_term':'#REF!|#DIV/0!|#VALUE!|#NAME\\?|#N/A','options':{'use_regex':True,'max_results':30},'summary':'formula error check'})
    print('errors inspection',e.ndjson[:1000])
except Exception as exc: print('inspect errors skipped',exc)
SpreadsheetFile.export_xlsx(wb).save(str(OUT))
print('EXPORTED',OUT,OUT.stat().st_size,OUT_CSV,OUT_CSV.stat().st_size)
