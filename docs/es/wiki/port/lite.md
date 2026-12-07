# Stockfish 11 lite

La [línea base](linea-base.md) mostró que Stockfish 11 ocupa 42 MB. La versión lite reduce las
tablas que más pesan, sin tocar la lógica del motor. Todos los recortes son opciones de compilación
en [`engine/sf11/retrofish.h`](https://github.com/clatza/retrofish/blob/main/engine/sf11/retrofish.h);
sin ninguna opción, el motor es idéntico al original.

## Recortes

| Opción | Original | Lite | Ahorro |
|---|---|---|---|
| `RF_PAWN_ENTRIES` (hash de peones) | 131,072 entradas, 11.5 MB | 1,024 entradas, 90 KB | 11.4 MB |
| `RF_MATERIAL_ENTRIES` (hash de material) | 8,192 entradas, 320 KB | 512 entradas, 20 KB | 300 KB |
| `RF_SINGLE_CONTHIST` (historial de continuación) | 4 tablas, 8 MB | 1 tabla, 2 MB | 6 MB |
| `RF_TT_KB` (tabla de transposición) | 1 MB mínimo | 512 KB | 512 KB |

Huella estimada de la versión lite: unos **6 MB** (código con biblioteca estándar ~1.7 MB en SH-4,
datos estáticos 1.2 MB, hilo de búsqueda 2.1 MB, tablas hash ~0.6 MB).

## Costo en Elo

800 partidas por variante contra Stockfish 11 original, a **20,000 nodos por jugada**, un hilo,
Hash de 1 MB para el original, aperturas aleatorias del libro `8moves_v3`
([official-stockfish/books](https://github.com/official-stockfish/books)), con
[fastchess](https://github.com/Disservin/fastchess). Script: [`tools/gauntlet.sh`](https://github.com/clatza/retrofish/blob/main/tools/gauntlet.sh).
Datos: [`data/fase2`](https://github.com/clatza/retrofish/tree/main/data/fase2).

| Variante | Elo contra el original | Partidas (G-P-E) |
|---|---|---|
| Lite (todos los recortes, TT 512 KB) | **0 ± 19** | 284-284-232 |
| Solo historial único | −2 ± 20 | 284-289-227 |
| Solo TT de 256 KB | −22 ± 20 | 260-310-230 |

Las tablas de peones y de material son **cachés puras**: reducirlas no cambia ni una jugada
(la firma del `bench` es idéntica), solo puede hacer el motor algo más lento.

## Conclusiones

- La versión lite no pierde fuerza medible a 20,000 nodos por jugada.
- El límite está en la tabla de transposición: por debajo de 512 KB empieza a costar Elo.
- Con ~6 MB, el motor ya cabe en Dreamcast, PSP, PS2, GameCube y Xbox. Para N64 (4-8 MB), DS (4 MB)
  y las consolas de 2 MB o menos hacen falta más recortes.

!!! info "Validez"
    Partidas a nodos fijos en PC. Miden el efecto de los recortes en la calidad de la búsqueda,
    no la velocidad en cada consola.
