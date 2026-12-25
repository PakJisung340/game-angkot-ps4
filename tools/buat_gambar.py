import random, cairosvg
from PIL import Image
F="font-family='Poppins' font-weight='900' text-anchor='middle'"
def langit(w,h,sx,sy,sr):
    return f"""<defs><linearGradient id='l' x1='0' y1='0' x2='0' y2='1'><stop offset='0' stop-color='#1b1f5e'/><stop offset='.45' stop-color='#a23b72'/><stop offset='.75' stop-color='#f5803e'/><stop offset='1' stop-color='#ffd36b'/></linearGradient>
<linearGradient id='c' x1='0' y1='0' x2='0' y2='1'><stop offset='0' stop-color='#ff4a3d'/><stop offset='1' stop-color='#a90f1c'/></linearGradient>
<linearGradient id='k' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='#bfe9ff'/><stop offset='1' stop-color='#24466b'/></linearGradient></defs>
<rect width='{w}' height='{h}' fill='url(#l)'/><circle cx='{sx}' cy='{sy}' r='{sr*1.5}' fill='#ffe9a0' opacity='.25'/><circle cx='{sx}' cy='{sy}' r='{sr}' fill='#ffe38a'/>"""
def kota(w,dasar,skala,warna,benih,jendela):
    r=random.Random(benih); s=''; x=-10
    while x<w:
        l=r.randint(30,80)*skala; t=r.randint(50,170)*skala
        s+=f"<rect x='{x}' y='{dasar-t}' width='{l}' height='{t}' fill='{warna}'/>"
        if jendela:
            y=dasar-t+10*skala
            while y<dasar-12*skala:
                i=x+8*skala
                while i<x+l-10*skala:
                    if r.random()<.35: s+=f"<rect x='{i}' y='{y}' width='{6*skala}' height='{8*skala}' fill='#ffd978' opacity='.85'/>"
                    i+=14*skala
                y+=18*skala
        x+=l+4*skala
    return s
def monas(x,dasar,s):
    return f"""<g transform='translate({x},{dasar}) scale({s})' fill='#3a1f4f'><path d='M-55 0 L-40 -25 L40 -25 L55 0Z'/><path d='M-9 -25 L-5 -245 L5 -245 L9 -25Z'/><rect x='-22' y='-258' width='44' height='13'/>
<path d='M-8 -258 C-22 -280 -4 -290 0 -312 C6 -290 22 -282 8 -258Z' fill='#ffc21f'/></g>"""
def angkot():   # tampak samping, menghadap kanan; kotak kira-kira -200..200 x -200..40
    s="""<ellipse cx='0' cy='34' rx='215' ry='15' fill='#000' opacity='.35'/>
<path d='M-190 10 L-190 -140 Q-188 -178 -150 -180 L75 -180 Q105 -178 122 -150 L152 -98 L188 -82 Q200 -74 200 -55 L200 10 Q198 22 184 22 L-178 22 Q-190 22 -190 10Z' fill='url(#c)' stroke='#3b0a12' stroke-width='6'/>
<rect x='-170' y='-198' width='230' height='12' rx='6' fill='#d9dde5' stroke='#3b0a12' stroke-width='4'/>
<rect x='-95' y='-222' width='120' height='28' rx='5' fill='#ffd21f' stroke='#3b0a12' stroke-width='4'/>
<text x='-35' y='-201' font-family='Poppins' font-weight='900' font-size='19' text-anchor='middle' fill='#3b0a12'>TN. ABANG</text>
<g fill='url(#k)' stroke='#3b0a12' stroke-width='5'><rect x='-172' y='-160' width='70' height='62' rx='9'/><rect x='-8' y='-160' width='62' height='62' rx='9'/><path d='M66 -160 L84 -160 Q98 -158 108 -142 L136 -98 L66 -98Z'/></g>
<rect x='-92' y='-163' width='72' height='180' rx='7' fill='#1d1020'/>
<circle cx='-55' cy='-128' r='19' fill='#c98a5e'/><path d='M-76 -132 Q-55 -165 -34 -132Z' fill='#1b1b22'/><path d='M-82 -70 Q-56 -125 -28 -70 L-28 -20 L-82 -20Z' fill='#2f9e6a'/>
<circle cx='96' cy='-125' r='16' fill='#b97a50'/><path d='M76 -98 Q96 -122 116 -98Z' fill='#f4f4f0'/>
<rect x='-190' y='-70' width='98' height='14' fill='#fff'/><rect x='-20' y='-70' width='220' height='14' fill='#fff'/><rect x='-190' y='-52' width='98' height='7' fill='#ffd21f'/><rect x='-20' y='-52' width='220' height='7' fill='#ffd21f'/>
<path d='M182 -50 L200 -52 L200 -28 L182 -28Z' fill='#fff3a8' stroke='#3b0a12' stroke-width='4'/><rect x='-196' y='-55' width='10' height='28' fill='#ffb020'/>
<rect x='176' y='0' width='30' height='18' rx='6' fill='#2b2b33'/><rect x='-198' y='0' width='26' height='18' rx='6' fill='#2b2b33'/>"""
    for x in (-132,128):
        s+=f"<circle cx='{x}' cy='14' r='47' fill='#3b0a12'/><circle cx='{x}' cy='16' r='39' fill='#17171c'/><circle cx='{x}' cy='16' r='20' fill='#c9ced8'/><circle cx='{x}' cy='16' r='6' fill='#555b66'/>"
    return s
def judul(x,y,a,b):
    g=lambda t,y,sz,c: f"<text x='{x}' y='{y}' {F} font-size='{sz}' fill='none' stroke='#2a0a2e' stroke-width='{sz*.16}' stroke-linejoin='round'>{t}</text><text x='{x}' y='{y}' {F} font-size='{sz}' fill='{c}'>{t}</text>"
    return g('SUPIR',y,a,'#ffffff')+g('ANGKOT',y+b*.98,b,'#ffd21f')+g('SIMULASI',y-a*.95,a*.48,'#ffffff')
def jalan(w,y,h):
    s=f"<rect x='0' y='{y}' width='{w}' height='{h-y}' fill='#2c2a36'/><rect x='0' y='{y}' width='{w}' height='6' fill='#a8a29a'/>"
    for x in range(20,w,110): s+=f"<rect x='{x}' y='{y+(h-y)*.7}' width='60' height='8' fill='#e8e4d8'/>"
    return s
def simpan(nama,w,h,isi,ss):
    cairosvg.svg2png(bytestring=f"<svg xmlns='http://www.w3.org/2000/svg' width='{w}' height='{h}' viewBox='0 0 {w} {h}'>{isi}</svg>".encode(),write_to='x.png',output_width=w*ss,output_height=h*ss)
    Image.open('x.png').convert('RGB').resize((w,h),Image.LANCZOS).save(nama,optimize=True)
simpan('icon0.png',512,512, langit(512,512,390,260,62)+kota(512,400,.9,'#6b2f66',3,False)+kota(512,412,.6,'#2b1640',8,True)+jalan(512,400,512)
  +f"<g transform='translate(258,432) scale(1.04)'>{angkot()}</g>"+judul(256,105,76,96),4)
simpan('pic1.png',1920,1080, langit(1920,1080,1430,560,150)+kota(1920,870,2.2,'#6b2f66',5,False)+monas(1090,870,2.1)+kota(1920,890,1.4,'#2b1640',11,True)+jalan(1920,870,1080)
  +f"<g transform='translate(1500,940) scale(2.0)'>{angkot()}</g>"+judul(520,250,135,170),2)
