# Regenerates docs/img/lily58-layer-*.svg for the README. Run: python3 tools/make_layer_images.py
# Key positions come from ZMK's Lily58 physical layout (app/dts/layouts/kata0510/lily58.dtsi).
import html, pathlib
P=[(0,.5),(1,.37),(2,.12),(3,0),(4,.12),(5,.25),(10.5,.25),(11.5,.12),(12.5,0),(13.5,.12),(14.5,.37),(15.5,.5),
(0,1.5),(1,1.37),(2,1.12),(3,1),(4,1.12),(5,1.25),(10.5,1.25),(11.5,1.12),(12.5,1),(13.5,1.12),(14.5,1.37),(15.5,1.5),
(0,2.5),(1,2.37),(2,2.12),(3,2),(4,2.12),(5,2.25),(10.5,2.25),(11.5,2.12),(12.5,2),(13.5,2.12),(14.5,2.37),(15.5,2.5),
(0,3.5),(1,3.37),(2,3.12),(3,3),(4,3.12),(5,3.25),(6,2.75),(9.5,2.75),(10.5,3.25),(11.5,3.12),(12.5,3),(13.5,3.12),(14.5,3.37),(15.5,3.5),
(2.5,4.12),(3.5,4.15),(4.5,4.25),(5.75,4,1.5,30,6.25,4.75),(9.75,4,1.5,-30,10.25,4.75),(11,4.25),(12,4.15),(13,4.15)]
LY={
'base':['`','1','2','3','4','5','6','7','8','9','0','-',
'Tab','q','w','e','r','t','y','u','i','o','p','[',
'EscCtl','a','s','d','f','g','h','j','k','l',';',"'",
'Shift','z','x','c','v','b','LANG',']','n','m',',','.','/','RShift',
'Alt','Win','Lower','Space','Enter','Raise','Bksp','='],
'lower':['F1','F2','F3','F4','F5','F6','F7','F8','F9','F10','F11','F12',
'','PgUp','Home','Up','End','','KP/','KP7','KP8','KP9','KP-','',
'','PgDn','Left','Down','Right','','KP*','KP4','KP5','KP6','KP+','',
'','Mute','VolDn','VolUp','Play','','','','','KP1','KP2','KP3','KPEnter','',
'','','','','KP0','KP.','',''],
'raise':['','BT1','BT2','BT3','BT4','BT5','','','','','','',
'','BTCLR','OUT','','','','','','','','','',
'','\\','Del','Ins','PrtSc','','','','','','','',
'','','','','','','','','','','','','','',
'UNLOCK','','','','','','','']}
HOLD={24:'hold Ctrl'}; HELD={'lower':52,'raise':55}
NEW={'`','-','[','EscCtl','LANG','='}
USS={'`':'~','1':'!','2':'@','3':'#','4':'$','5':'%','6':'^','7':'&','8':'*','9':'(','0':')','-':'_','=':'+','[':'{',']':'}','\\':'|',';':':',"'":'"',',':'<','.':'>','/':'?'}
TH={'`':['_','%'],'1':['ๅ','+'],'2':['/','๑'],'3':['-','๒'],'4':['ภ','๓'],'5':['ถ','๔'],'6':['ุ','ู'],'7':['ึ','฿'],'8':['ค','๕'],'9':['ต','๖'],'0':['จ','๗'],'-':['ข','๘'],'=':['ช','๙'],'q':['ๆ','๐'],'w':['ไ','"'],'e':['ำ','ฎ'],'r':['พ','ฑ'],'t':['ะ','ธ'],'y':['ั','ํ'],'u':['ี','๊'],'i':['ร','ณ'],'o':['น','ฯ'],'p':['ย','ญ'],'[':['บ','ฐ'],']':['ล',','],'\\':['ฃ','ฅ'],'a':['ฟ','ฤ'],'s':['ห','ฆ'],'d':['ก','ฏ'],'f':['ด','โ'],'g':['เ','ฌ'],'h':['้','็'],'j':['่','๋'],'k':['า','ษ'],'l':['ส','ศ'],';':['ว','ซ'],"'":['ง','.'],'z':['ผ','('],'x':['ป',')'],'c':['แ','ฉ'],'v':['อ','ฮ'],'b':['ิ','ฺ'],'n':['ื','์'],'m':['ท','?'],',':['ม','ฒ'],'.':['ใ','ฬ'],'/':['ฝ','ฦ']}
KP={f'KP{i}':str(i) for i in range(10)}; KP.update({'KP.':'.','KP/':'/','KP*':'*','KP-':'-','KP+':'+'})
LAB={'Tab':'Tab','Shift':'Shift','RShift':'Shift','Alt':'Alt/⌥','Win':'⌘/Win','Lower':'Lower','Raise':'Raise','Space':'Space','Bksp':'⌫','Enter':'Enter','Del':'Del','Ins':'Ins','PrtSc':'PrtSc','EscCtl':'Esc','LANG':'EN/TH','Home':'Home','End':'End','PgUp':'PgUp','PgDn':'PgDn','Left':'←','Down':'↓','Up':'↑','Right':'→','KPEnter':'Enter','Mute':'Mute','VolDn':'Vol−','VolUp':'Vol+','Play':'Play','BTCLR':'BT clr','OUT':'USB/BT','UNLOCK':'Studio'}
COMB=set(chr(c) for c in [0x0E31]+list(range(0x0E34,0x0E3B))+list(range(0x0E47,0x0E4F)))
disp=lambda c:'◌'+c if c in COMB else c
ACC={'base':'#16181c','lower':'#c8321f','raise':'#0f7d43'}
HELDFILL={'lower':'#ff7a68','raise':'#4fd68a'}
FONT="IBM Plex Sans Thai, Noto Sans Thai, Thonburi, Leelawadee UI, Tahoma, Loma, Garuda, sans-serif"
U=58; PAD=18; GAPX=1.0  # visual gap added between halves (in key units)

def svg(ly,title):
    W=int(PAD*2+(16.5+GAPX)*U); H=int(PAD*2+5.75*U+30)
    o=[f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" font-family="{FONT}">',
       f'<rect width="{W}" height="{H}" rx="14" fill="#23262b"/>',
       f'<text x="{PAD}" y="{H-12}" font-size="13" fill="#c4c8ce">{html.escape(title)}</text>']
    for i,p in enumerate(P):
        x0,y=p[0],p[1]; h=p[2] if len(p)>2 else 1; rot=p[3] if len(p)>3 else 0
        rx=p[4] if len(p)>3 else 0; ry=p[5] if len(p)>3 else 0
        shift=GAPX if x0>=8 else 0
        X=PAD+(x0+shift)*U; Y=PAD+y*U; w=U*.92; hh=U*(h-.08)
        own=LY[ly][i]; b=LY['base'][i]; k=own or b
        held= ly!='base' and not own and HELD[ly]==i
        tr= not own and not held
        fill=HELDFILL[ly] if held else '#efece5'
        ink='#16181c' if (tr or held) else ACC[ly]
        op='0.35' if tr else '1'
        tf=f' transform="rotate({rot} {PAD+(rx+shift)*U:.1f} {PAD+ry*U:.1f})"' if rot else ''
        g=[f'<g{tf}>',f'<rect x="{X:.1f}" y="{Y:.1f}" width="{w:.1f}" height="{hh:.1f}" rx="9" fill="{fill}"/>']
        hold=HOLD.get(i) if ly=='base' else None
        if hold: g.append(f'<rect x="{X:.1f}" y="{Y:.1f}" width="{w:.1f}" height="15" rx="7" fill="#ffd23f"/><text x="{X+w/2:.1f}" y="{Y+11:.1f}" font-size="10" font-weight="700" text-anchor="middle" fill="#5a4a00">{hold}</text>')
        if ly=='base' and k in NEW: g.append(f'<circle cx="{X+w-8:.1f}" cy="{Y+hh-8:.1f}" r="4" fill="#ffd23f" stroke="#16181c" stroke-width=".6"/>')
        if k in TH:
            en=k.upper() if k.isalpha() else k; ens='' if k.isalpha() else USS.get(k,'')
            g.append(f'<g opacity="{op}"><text x="{X+6:.1f}" y="{Y+16:.1f}" font-size="13" font-weight="700" fill="{ink}">{html.escape(en)}</text>')
            if ens: g.append(f'<text x="{X+19:.1f}" y="{Y+16:.1f}" font-size="11" fill="#6b7079">{html.escape(ens)}</text>')
            g.append(f'<text x="{X+w-6:.1f}" y="{Y+16:.1f}" font-size="12" text-anchor="end" fill="#6b7079">{html.escape(disp(TH[k][1]))}</text>')
            g.append(f'<text x="{X+w/2:.1f}" y="{Y+hh-8:.1f}" font-size="18" text-anchor="middle" fill="{ink}">{html.escape(disp(TH[k][0]))}</text></g>')
        else:
            lab=KP.get(k) or LAB.get(k,k)
            fs=19 if len(lab)<=2 else (14 if len(lab)<=4 else 11.5)
            g.append(f'<text x="{X+w/2:.1f}" y="{Y+hh/2+fs*.36+(6 if hold else 0):.1f}" font-size="{fs}" font-weight="700" text-anchor="middle" fill="{ink}" opacity="{op}">{html.escape(lab)}</text>')
            if k in KP: g.append(f'<text x="{X+6:.1f}" y="{Y+hh-6:.1f}" font-size="10" fill="#6b7079" opacity="{op}">pad</text>')
        g.append('</g>'); o+=g
    o.append('</svg>'); return '\n'.join(o)

OUT=pathlib.Path(__file__).resolve().parent.parent/'docs'/'img'; OUT.mkdir(parents=True,exist_ok=True)
for ly,t in (('base','Base · English top-left, Thai bottom, Thai with Shift top-right · yellow band = hold action · yellow dot = added or moved for Thai'),
             ('lower','Lower (hold left thumb) · F-keys, arrows, media, numpad on keypad codes · faded = falls through to base'),
             ('raise','Raise (hold right thumb) · Bluetooth 1–5, BT clr, USB/BT, \\ (ฃ), Del, Ins, PrtSc, Studio unlock')):
    (OUT/f'lily58-layer-{ly}.svg').write_text(svg(ly,t))
print('ok')
