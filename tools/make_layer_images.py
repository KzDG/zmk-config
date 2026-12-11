# Regenerates docs/img/orca-layer-*.svg for the README. Run: python3 tools/make_layer_images.py
import html
LY={
'base':{'l':[['Esc','q','w','e','r','t'],['Tab','a','s','d','f','g'],['Shift','z','x','c','v','b','LANG'],['Ctrl','Alt','Win','Fn2','Fn1'],['Space']],
        'r':[['y','u','i','o','p','Bksp'],['h','j','k','l',';',"'"],['[','n','m',',','.','/','-'],['Enter',']','=','\\','RShift']]},
'fn1':{'l':[['`','1','2','3','4','5'],['','Home','PgUp','PgDn','End',''],['','','','','','',''],['','','','',''],['']],
       'r':[['6','7','8','9','0','Del'],['Left','Down','Up','Right','',''],['','','','','','',''],['','','','','']]},
'fn2':{'l':[['F1','F2','F3','F4','F5','F6'],['F7','F8','F9','F10','F11','F12'],['','BT1','BT2','BT3','24G','Mute','Play'],['','','','',''],['']],
       'r':[['KP/','KP7','KP8','KP9','KP-',''],['KP*','KP4','KP5','KP6','KP+',''],['','','KP1','KP2','KP3','KPEnter',''],['','KP0','KP.','VolDn','VolUp']]},
'mouse':{'l':[['','','','','',''],['','','','','',''],['','','','','','',''],['','','','',''],['']],
       'r':[['','MClick','','','',''],['Back','LClick','RClick','Fwd','',''],['','','','','','',''],['','','','','']]}}
HOLD={}
USS={'`':'~','1':'!','2':'@','3':'#','4':'$','5':'%','6':'^','7':'&','8':'*','9':'(','0':')','-':'_','=':'+','[':'{',']':'}','\\':'|',';':':',"'":'"',',':'<','.':'>','/':'?'}
TH={'`':['_','%'],'1':['ๅ','+'],'2':['/','๑'],'3':['-','๒'],'4':['ภ','๓'],'5':['ถ','๔'],'6':['ุ','ู'],'7':['ึ','฿'],'8':['ค','๕'],'9':['ต','๖'],'0':['จ','๗'],'-':['ข','๘'],'=':['ช','๙'],'q':['ๆ','๐'],'w':['ไ','"'],'e':['ำ','ฎ'],'r':['พ','ฑ'],'t':['ะ','ธ'],'y':['ั','ํ'],'u':['ี','๊'],'i':['ร','ณ'],'o':['น','ฯ'],'p':['ย','ญ'],'[':['บ','ฐ'],']':['ล',','],'\\':['ฃ','ฅ'],'a':['ฟ','ฤ'],'s':['ห','ฆ'],'d':['ก','ฏ'],'f':['ด','โ'],'g':['เ','ฌ'],'h':['้','็'],'j':['่','๋'],'k':['า','ษ'],'l':['ส','ศ'],';':['ว','ซ'],"'":['ง','.'],'z':['ผ','('],'x':['ป',')'],'c':['แ','ฉ'],'v':['อ','ฮ'],'b':['ิ','ฺ'],'n':['ื','์'],'m':['ท','?'],',':['ม','ฒ'],'.':['ใ','ฬ'],'/':['ฝ','ฦ']}
KP={f'KP{i}':str(i) for i in range(10)}; KP.update({'KP.':'.','KP/':'/','KP*':'*','KP-':'-','KP+':'+'})
LAB={'Tab':'Tab','Shift':'Shift','Win':'⌘/Win','Fn1':'Fn1','Fn2':'Fn2','Space':'Space','Bksp':'⌫','Enter':'Enter','Del':'Del','Esc':'Esc','LANG':'EN/TH','Home':'Home','End':'End','PgUp':'PgUp','PgDn':'PgDn','Left':'←','Down':'↓','Up':'↑','Right':'→','KPEnter':'Enter','VolDn':'Vol−','VolUp':'Vol+','Play':'Play','BT1':'BT1','BT2':'BT2','BT3':'BT3','BTCLR':'BT clr','OUT':'USB/BT','Ctrl':'Ctrl','Alt':'Opt/⌥','RShift':'Shift','24G':'2.4G','Mute':'Mute','LClick':'L click','RClick':'R click','MClick':'M click','Back':'Back','Fwd':'Fwd','F10':'F10','F11':'F11','F12':'F12'}
COMB=set(chr(c) for c in list(range(0x0E31,0x0E32))+list(range(0x0E34,0x0E3B))+list(range(0x0E47,0x0E4F)))
disp=lambda c: '◌'+c if c in COMB else c
SL=[.6,.52,.21,0,.05,.07,.1]; SR=[.1,.07,.05,0,.21,.52,.6]; ROFF=[1,1,0,2]
def pos(s,r,c):
    if s=='l':
        if r==4: return (5.4,3.3,12)
        return (6.1 if c==6 else c, r+SL[c], 0)
    col=c+ROFF[r]
    if r==3 and c==0: return (col,3.12,-6)
    return (col, r+SR[col], 0)
NEW={'base':{'LANG','[',']','=','\\',"'",'Enter','RShift'},'fn1':set('0123456789`')}
ACC={'base':'#16181c','fn1':'#c8321f','fn2':'#0f7d43','mouse':'#1c58c7'}
U=62; GAP=1.1*U; PAD=16
FONT="IBM Plex Sans Thai, Noto Sans Thai, Thonburi, Leelawadee UI, Tahoma, Loma, Garuda, sans-serif"
def svg(ly,title):
    W=int(PAD*2+14.2*U+GAP); H=int(PAD*2+4.6*U+30)
    out=[f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" font-family="{FONT}">',
         f'<rect width="{W}" height="{H}" rx="14" fill="#23262b"/>',
         f'<text x="{PAD}" y="{H-12}" font-size="13" fill="#c4c8ce">{html.escape(title)}</text>']
    for s,ox in (('l',PAD),('r',PAD+7.1*U+GAP)):
        for r,row in enumerate(LY['base'][s]):
            for c,b in enumerate(row):
                own=LY[ly][s][r][c]; k=own or b
                x,y,a=pos(s,r,c); X=ox+x*U; Y=PAD+y*U; w=U*.92
                held = ly in ('fn1','fn2') and not own and b==('Fn1' if ly=='fn1' else 'Fn2')
                tr = not own and not held
                fill = ('#ff7a68' if ly=='fn1' else '#4fd68a') if held else '#efece5'
                ink = '#16181c' if (tr or held) else ACC[ly]
                op = '0.35' if tr else '1'
                g=[f'<g transform="rotate({a} {X+w/2:.1f} {Y+w/2:.1f})">',
                   f'<rect x="{X:.1f}" y="{Y:.1f}" width="{w:.1f}" height="{w:.1f}" rx="9" fill="{fill}"/>']
                hold=HOLD.get(f'{s}{r}{c}') if ly=='base' else None
                if hold: g.append(f'<rect x="{X:.1f}" y="{Y:.1f}" width="{w:.1f}" height="15" rx="7" fill="#ffd23f"/><text x="{X+w/2:.1f}" y="{Y+11:.1f}" font-size="10" font-weight="700" text-anchor="middle" fill="#5a4a00">{hold}</text>')
                if own and k in NEW.get(ly,()): g.append(f'<circle cx="{X+w-8:.1f}" cy="{Y+w-8:.1f}" r="4" fill="#ffd23f" stroke="#16181c" stroke-width=".6"/>')
                if k in TH:
                    en = k.upper() if k.isalpha() else k
                    ens = '' if k.isalpha() else USS.get(k,'')
                    ty = Y+(18 if hold else 0)
                    g.append(f'<g opacity="{op}"><text x="{X+6:.1f}" y="{ty+16:.1f}" font-size="14" font-weight="700" fill="{ink}">{html.escape(en)}</text>')
                    if ens: g.append(f'<text x="{X+20:.1f}" y="{ty+16:.1f}" font-size="11" fill="#6b7079">{html.escape(ens)}</text>')
                    g.append(f'<text x="{X+w-6:.1f}" y="{ty+16:.1f}" font-size="12" text-anchor="end" fill="#6b7079">{html.escape(disp(TH[k][1]))}</text>')
                    g.append(f'<text x="{X+w/2:.1f}" y="{Y+w-8:.1f}" font-size="{19 if not hold else 16}" text-anchor="middle" fill="{ink}">{html.escape(disp(TH[k][0]))}</text></g>')
                else:
                    lab = KP.get(k) or LAB.get(k,k)
                    fs = 20 if len(lab)<=2 else (15 if len(lab)<=4 else 12)
                    g.append(f'<text x="{X+w/2:.1f}" y="{Y+w/2+fs*.36+(6 if hold else 0):.1f}" font-size="{fs}" font-weight="700" text-anchor="middle" fill="{ink}" opacity="{op}">{html.escape(lab)}</text>')
                    if k in KP: g.append(f'<text x="{X+6:.1f}" y="{Y+w-6:.1f}" font-size="10" fill="#6b7079" opacity="{op}">pad</text>')
                g.append('</g>'); out+= g
    bx=PAD+7.1*U+GAP+.1*U; by=PAD+3.2*U; d=1.05*U
    ring='#79acff' if ly=='mouse' else '#121417'
    out.append(f'<circle cx="{bx+d/2:.1f}" cy="{by+d/2:.1f}" r="{d/2+4:.1f}" fill="{ring}"/><circle cx="{bx+d/2:.1f}" cy="{by+d/2:.1f}" r="{d/2:.1f}" fill="#7c838c"/><circle cx="{bx+d*.38:.1f}" cy="{by+d*.34:.1f}" r="{d*.16:.1f}" fill="#c9ced6"/>')
    wx=PAD+6.4*U; wy=PAD+3.3*U
    out.append(f'<rect x="{wx:.1f}" y="{wy:.1f}" width="{.42*U:.1f}" height="{.95*U:.1f}" rx="7" fill="#2c3036" stroke="{ring}" stroke-width="2"/>')
    for i in range(1,8): out.append(f'<line x1="{wx+4:.1f}" x2="{wx+.42*U-4:.1f}" y1="{wy+i*.95*U/8:.1f}" y2="{wy+i*.95*U/8:.1f}" stroke="#4a5058" stroke-width="2"/>')
    out.append('</svg>'); return '\n'.join(out)
OUT=__import__('pathlib').Path(__file__).resolve().parent.parent/'docs'/'img'
OUT.mkdir(parents=True,exist_ok=True)
for ly,t in (('base','Base layer · English top-left, Thai bottom, Thai with Shift top-right · yellow dot = added or moved for Thai'),
             ('fn1','Fn1 (hold left thumb) · number row: digits in English, Thai letters in Thai · faded = falls through to base'),
             ('fn2','Fn2 (hold) · numpad sends keypad codes, so digits work in Thai too · device keys BT1-3 and 2.4G under Z X C V'),
             ('mouse','Mouse (Auto Mouse Layer: turns on when the trackball moves) · clicks under your right fingers · left wheel scrolls')):
    open(OUT/f'orca-layer-{ly}.svg','w').write(svg(ly,t))
print('ok')
