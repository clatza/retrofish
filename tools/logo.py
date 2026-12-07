# Genera el logo pixel art de Retrofish (pez 16x16 con la paleta del pez de Stockfish) como SVG.
# Uso: python3 tools/logo.py docs/es/assets/logo.svg
import sys
G = [
"................",
"................",
"......XXXX......",
".....XFFFFX.....",
"....XSSSSSSX.XX.",
"...XSSPSSPSSXTX.",
"..XSWESSSSSPSTX.",
".XSSSESSPSSSSTX.",
".XLLLLLLLLLLLTX.",
"..XBBBPBBBBBBTX.",
"...XBBBBPBBBXTX.",
"....XBBBBBBX.XX.",
".....XFFFFX.....",
"......XXXX......",
"................",
"................",
]
C = {
    "X": "#24382c",  # contorno verde oscuro
    "S": "#d9d6c6",  # lomo plateado
    "B": "#bdb8a2",  # vientre en sombra
    "L": "#f2efe3",  # línea lateral
    "P": "#6b6a5c",  # manchas
    "F": "#c9b98a",  # aletas
    "T": "#b5a576",  # cola
    "W": "#f6f3e8",  # brillo del ojo
    "E": "#1c1c18",  # ojo
}
out = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 16 16" shape-rendering="crispEdges" width="256" height="256">']
for y, row in enumerate(G):
    for x, ch in enumerate(row):
        if ch in C:
            out.append(f'<rect x="{x}" y="{y}" width="1" height="1" fill="{C[ch]}"/>')
out.append("</svg>")
open(sys.argv[1], "w").write("\n".join(out) + "\n")
