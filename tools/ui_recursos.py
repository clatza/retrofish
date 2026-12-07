# Genera ui/recursos.h: fuente de texto, piezas en pixel art y el pez del logo para la interfaz.
# Las piezas salen de los glifos de ajedrez de DejaVu Sans (licencia libre Bitstream Vera/DejaVu),
# dibujados a 26 px y ampliados x2 para el estilo pixel art. Uso: python3 tools/ui_recursos.py ui/recursos.h
import sys
from collections import deque
from PIL import Image, ImageDraw, ImageFont

FONT = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
FONTB = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf"
SANS = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
EXTRA = "áéíóúñÁÉÍÓÚÑ¿¡·…"
CHARS = [chr(c) for c in range(32, 127)] + list(EXTRA)

out = ["// Generado por tools/ui_recursos.py. No editar a mano.", "#pragma once", "#include <cstdint>", ""]

def fuente(nombre, path, size):
    f = ImageFont.truetype(path, size)
    asc, desc = f.getmetrics()
    w = int(round(f.getlength("M"))); h = asc + desc
    data = []
    for ch in CHARS:
        im = Image.new("L", (w, h), 0)
        ImageDraw.Draw(im).text((0, 0), ch, font=f, fill=255)
        data += [v >> 4 for v in im.get_flattened_data()]  # alfa de 4 bits
    packed = [(data[i] << 4) | (data[i + 1] if i + 1 < len(data) else 0) for i in range(0, len(data), 2)]
    out.append(f"static const int {nombre}_W = {w}, {nombre}_H = {h};")
    out.append(f"static const uint8_t {nombre}_DATA[] = {{" + ",".join(map(str, packed)) + "};")

out.append("static const char* const FUENTE_EXTRA = \"" + EXTRA + "\"; // índices 95 en adelante")
fuente("FUENTE", FONT, 15)
fuente("FUENTE_G", FONTB, 20)

# Piezas: índice 0..5 = peón, caballo, alfil, torre, dama, rey. Valores: 0 vacío, 1 relleno, 2 contorno, 3 detalle
# Se dibujan a 8x en alta resolución, se rellena la silueta y se reduce a 26x26 por mayoría.
B = 26; K = 8; H = B * K
glifos = "♙♘♗♖♕♔"; solidos = "♟♞♝♜♛♚"
f = ImageFont.truetype(SANS, 25 * K)
piezas = []
for g, gs in zip(glifos, solidos):
    im = Image.new("L", (H, H), 0); ims = Image.new("L", (H, H), 0)
    d = ImageDraw.Draw(im)
    l, t, r, b = d.textbbox((0, 0), g, font=f)
    pos = ((H - (r - l)) / 2 - l, (H - (b - t)) / 2 - t)
    d.text(pos, g, font=f, fill=255)
    ImageDraw.Draw(ims).text(pos, gs, font=f, fill=255)
    # silueta: unión del glifo sólido y del contorno
    im2 = Image.new("L", (H, H), 0); im2.paste(255, mask=ims.point(lambda v: 255 if v >= 128 else 0))
    sol = im2.load()
    px = im.load()
    fuera = bytearray(H * H)
    q = deque([(0, 0)])
    while q:
        x, y = q.popleft()
        if 0 <= x < H and 0 <= y < H and not fuera[y * H + x] and px[x, y] < 128 and sol[x, y] < 128:
            fuera[y * H + x] = 1
            q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    # distancia de cada punto a la zona de fuera, para no confundir el contorno con detalles
    dist = [10 ** 6] * (H * H); q = deque()
    for i in range(H * H):
        if fuera[i]: dist[i] = 0; q.append(i)
    while q:
        i = q.popleft(); x, y = i % H, i // H
        for j in ((i + 1) if x + 1 < H else -1, (i - 1) if x > 0 else -1, i + H if y + 1 < H else -1, i - H if y > 0 else -1):
            if j >= 0 and dist[j] > dist[i] + 1: dist[j] = dist[i] + 1; q.append(j)
    sil = [[0] * B for _ in range(B)]; lin = [[0] * B for _ in range(B)]
    for y in range(B):
        for x in range(B):
            n = l2 = 0
            for yy in range(y * K, y * K + K):
                for xx in range(x * K, x * K + K):
                    if not fuera[yy * H + xx]:
                        n += 1
                        if px[xx, yy] >= 128 and dist[yy * H + xx] > int(K * 1.6): l2 += 1
            sil[y][x] = n * 2 >= K * K
            lin[y][x] = l2 * 3 >= K * K
    m = []
    for y in range(B):
        for x in range(B):
            if not sil[y][x]: v = 0
            else:
                borde = any(not (0 <= x + dx < B and 0 <= y + dy < B) or not sil[y + dy][x + dx]
                            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                v = 2 if borde else (3 if lin[y][x] else 1)
            m.append(v)
    piezas.append(m)
# La dama de DejaVu queda con picos de 1 px a este tamaño: se dibuja a mano (# contorno, . relleno, o detalle)
DAMA = [
"                          ",
"                          ",
"                          ",
"            ##            ",
"     ##    #..#    ##     ",
"    #..#    ##    #..#    ",
"     ##  ## ## ##  ##     ",
"     #.##..#..#..##.#     ",
"     #..#..#..#..#..#     ",
"     #..............#     ",
"      #............#      ",
"      #............#      ",
"       #..........#       ",
"       #oooooooooo#       ",
"        #........#        ",
"        #........#        ",
"        #........#        ",
"       #..........#       ",
"       #oooooooooo#       ",
"      #............#      ",
"      #............#      ",
"      ##############      ",
"                          ",
"                          ",
"                          ",
"                          ",
]
piezas[4] = [{" ": 0, ".": 1, "#": 2, "o": 3}[c] for row in DAMA for c in row]
out.append(f"static const int PIEZA_B = {B}; // se dibujan ampliadas x2")
out.append("static const uint8_t PIEZAS[6][%d] = {" % (B * B) + ",".join("{" + ",".join(map(str, p)) + "}" for p in piezas) + "};")

# Pez del logo (mismo dibujo que tools/logo.py)
G = ["................","................","......XXXX......",".....XFFFFX.....","....XSSSSSSX.XX.","...XSSPSSPSSXTX.","..XSWESSSSSPSTX.",".XSSSESSPSSSSTX.",".XLLLLLLLLLLLTX.","..XBBBPBBBBBBTX.","...XBBBBPBBBXTX.","....XBBBBBBX.XX.",".....XFFFFX.....","......XXXX......","................","................"]
C = {"X": 0x13211a, "S": 0xd9d6c6, "B": 0xbdb8a2, "L": 0xf2efe3, "P": 0x6b6a5c, "F": 0xc9b98a, "T": 0xb5a576, "W": 0xf6f3e8, "E": 0x1c1c18}
def rgb565(c): return ((c >> 19) << 11) | (((c >> 10) & 63) << 5) | ((c >> 3) & 31)
out.append("static const uint16_t PEZ[16 * 16] = {" + ",".join(str(rgb565(C[ch])) if ch in C else "1" for row in G for ch in row) + "}; // 1 = transparente")
open(sys.argv[1], "w").write("\n".join(out) + "\n")
