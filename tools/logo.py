# Genera el logo pixel art de Retrofish (pez original, 16x16) como SVG.
import sys
G = [
"................",
"................",
"......XXXX......",
".....XLLLLX.....",
"....XLLLLLLX.XX.",
"...XLLLLLLLLXLX.",
"..XLWDLLLLLLLLX.",
".XLLDDLLLLLLLLX.",
".XLLLLLLLLLLLLX.",
"..XLLLLLLLLLLLX.",
"...XLLLLLLLLXLX.",
"....XLLLLLLX.XX.",
".....XLLLLX.....",
"......XXXX......",
"................",
"................",
]
C = {"X": "#1b2a41", "L": "#3fa7d6", "W": "#ffffff", "D": "#1b2a41"}
s = 16
out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {s} {s}" shape-rendering="crispEdges" width="256" height="256">']
for y, row in enumerate(G):
    for x, ch in enumerate(row):
        if ch in C:
            out.append(f'<rect x="{x}" y="{y}" width="1" height="1" fill="{C[ch]}"/>')
out.append("</svg>")
open(sys.argv[1], "w").write("\n".join(out) + "\n")
