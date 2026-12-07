# Genera el logo pixel art de Retrofish: pez 16x16 con la paleta del pez de Stockfish sobre tablero verde 20x20.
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
    "X": "#13211a",  # contorno verde oscuro
    "S": "#d9d6c6",  # lomo plateado
    "B": "#bdb8a2",  # vientre en sombra
    "L": "#f2efe3",  # línea lateral
    "P": "#6b6a5c",  # manchas
    "F": "#c9b98a",  # aletas
    "T": "#b5a576",  # cola
    "W": "#f6f3e8",  # brillo del ojo
    "E": "#1c1c18",  # ojo
}
N = 20
LIGHT, DARK = "#7fae86", "#2a5a43"
def inround(x, y, r=4):
    cx = min(max(x, r - 0.5), N - r - 0.5); cy = min(max(y, r - 0.5), N - r - 0.5)
    return (x - cx) ** 2 + (y - cy) ** 2 <= r * r + 0.3
out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {N} {N}" shape-rendering="crispEdges" width="320" height="320">']
for y in range(N):
    for x in range(N):
        if inround(x, y):
            fill = LIGHT if (x < N // 2) == (y < N // 2) else DARK
            out.append(f'<rect x="{x}" y="{y}" width="1" height="1" fill="{fill}"/>')
for y, row in enumerate(G):
    for x, ch in enumerate(row):
        if ch in C:
            out.append(f'<rect x="{x + 2}" y="{y + 2}" width="1" height="1" fill="{C[ch]}"/>')
out.append("</svg>")
open(sys.argv[1], "w").write("\n".join(out) + "\n")
