# Genera el logo pixel art de Retrofish: dibujo vectorial -> raster 40x40 -> paleta fija -> SVG de pixeles.
# Uso: python3 tools/logo.py 40  (requiere cairosvg y Pillow)
import sys, io, cairosvg
from PIL import Image
S=320
svg=f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {S} {S}">
<defs><clipPath id="r"><rect x="0" y="0" width="{S}" height="{S}" rx="50"/></clipPath></defs>
<g clip-path="url(#r)">
 <rect x="0" y="0" width="160" height="160" fill="#6fa07c"/>
 <rect x="160" y="0" width="160" height="160" fill="#1f4a37"/>
 <rect x="0" y="160" width="160" height="160" fill="#1f4a37"/>
 <rect x="160" y="160" width="160" height="160" fill="#6fa07c"/>
</g>
<!-- joystick base -->
<rect x="22" y="190" width="120" height="108" fill="#141414" stroke="#0a120d" stroke-width="10"/>
<rect x="27" y="195" width="110" height="10" fill="#3a3a3a"/>
<rect x="27" y="270" width="110" height="22" fill="#7a4a22"/>
<rect x="38" y="212" width="26" height="22" fill="#d8402a"/>
<rect x="38" y="212" width="10" height="8" fill="#ff7a5c"/>
<circle cx="88" cy="240" r="22" fill="#2e2e2e"/>
<g transform="translate(88,240) rotate(-45)">
 <!-- stick -->
 <rect x="0" y="-9" width="95" height="18" fill="#1b1b1b" stroke="#0a120d" stroke-width="6"/>
 <rect x="0" y="-9" width="95" height="6" fill="#4a4a4a"/>
 <!-- collar -->
 <rect x="88" y="-22" width="18" height="44" fill="#d8402a" stroke="#0a120d" stroke-width="6"/>
 <!-- fish body -->
 <path d="M104,-30 C150,-48 215,-40 250,-12 L250,12 C215,40 150,48 104,30 Z" fill="#d8d4c2" stroke="#0a120d" stroke-width="8"/>
 <path d="M104,0 L104,30 C150,48 215,40 250,12 L250,0 Z" fill="#b9b4a0"/>
 <!-- tail -->
 <path d="M246,0 L300,-42 L290,0 L300,42 Z" fill="#c9b98a" stroke="#0a120d" stroke-width="8" stroke-linejoin="round"/>
 <!-- dorsal + ventral -->
 <path d="M140,-40 L170,-86 L215,-36 Z" fill="#c9b98a" stroke="#0a120d" stroke-width="7" stroke-linejoin="round"/>
 <path d="M150,40 L175,78 L205,36 Z" fill="#c9b98a" stroke="#0a120d" stroke-width="7" stroke-linejoin="round"/>
 <!-- lateral line -->
 <rect x="110" y="-6" width="135" height="6" fill="#f3f0e4"/>
 <!-- spots -->
 <rect x="130" y="-28" width="10" height="10" fill="#5e5d52"/>
 <rect x="170" y="-26" width="10" height="10" fill="#5e5d52"/>
 <rect x="210" y="-20" width="10" height="10" fill="#5e5d52"/>
 <rect x="150" y="12" width="10" height="10" fill="#5e5d52"/>
 <rect x="195" y="14" width="10" height="10" fill="#5e5d52"/>
</g>
</svg>'''
open('vec.svg','w').write(svg)
N=int(sys.argv[1]) if len(sys.argv)>1 else 32
png=cairosvg.svg2png(bytestring=svg.encode(),output_width=N,output_height=N)
im=Image.open(io.BytesIO(png)).convert('RGBA')
pal=["#6fa07c","#1f4a37","#141414","#7a4a22","#d8402a","#ff7a5c","#1b1b1b","#454545","#0a120d","#d8d4c2","#b9b4a0","#c9b98a","#f3f0e4","#5e5d52"]
P=[tuple(int(h[i:i+2],16) for i in (1,3,5)) for h in pal]
out=[f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {N} {N}" shape-rendering="crispEdges" width="512" height="512">']
for y in range(N):
    for x in range(N):
        r,g,b,a=im.getpixel((x,y))
        if a<128: continue
        c=min(range(len(P)),key=lambda i:sum((P[i][k]-(r,g,b)[k])**2 for k in range(3)))
        out.append(f'<rect x="{x}" y="{y}" width="1" height="1" fill="{pal[c]}"/>')
out.append('</svg>')
open('logo.svg','w').write('\n'.join(out))
cairosvg.svg2png(url='logo.svg',write_to='logo.png',output_width=512,output_height=512)
