# Línea base en PC

Antes de tocar una consola hay que saber cuánto pide Stockfish 11 tal como viene. Medido el
7 de diciembre de 2026 con el tag oficial `sf_11`, un hilo, tabla de transposición de 1 MB
(el mínimo) y el `bench` por defecto. Script: [`tools/baseline.sh`](https://github.com/clatza/retrofish/blob/main/tools/baseline.sh).

## Firma del bench

| Plataforma | Cómo se corrió | Nodos | NPS |
|---|---|---|---|
| x86-64 (Xeon 2.3 GHz) | Nativo | 5,156,767 | 2,070,990 |
| MIPS 32 bits big-endian | GCC cruzado + qemu-mips | 5,156,767 | No representativo (emulado) |
| Hitachi SH-4 | GCC cruzado + qemu-sh4 | 5,156,767 | No representativo (emulado) |

Los nodos coinciden en las tres. Eso confirma que el código de Stockfish 11 da exactamente la misma
búsqueda en una CPU de 32 bits, big-endian (como la de la N64) y en la familia SH (Dreamcast y,
con su antecesor SH-2, Saturn). El NPS bajo qemu no mide la consola real y no se usará.

## Memoria

| Componente | Tamaño | Notas |
|---|---|---|
| Código (x86-64) | 336 KB | Sección `text` |
| Datos estáticos | 1.2 MB | Sección `bss` |
| ↳ Tabla magic de torres | 800 KB | `RookTable` |
| ↳ Tabla magic de alfiles | 41 KB | `BishopTable` |
| ↳ Tablas cuckoo, PopCnt16, LineBB, KPK, etc. | ~250 KB | |
| Historial de continuación (por hilo) | 8 MB | `continuationHistory[2][2]`, 4 tablas de 2 MB |
| Tabla hash de peones (por hilo) | 11.5 MB | 131,072 entradas de 88 bytes |
| Tabla hash de material (por hilo) | 320 KB | 8,192 entradas de 40 bytes |
| Tabla de transposición | 1 MB | Mínimo permitido |
| **Memoria residente medida** | **42 MB** | El proceso completo |

Los componentes identificados suman unos 23 MB; el resto de los 42 MB medidos
(pila del hilo de búsqueda, bibliotecas, etc.) está por desglosar.

## Qué significa para las consolas

Stockfish 11 tal como viene necesita alrededor de **20 veces la RAM de una PlayStation** y más del
doble de la de una Dreamcast. Los dos grandes consumidores no son las tablas de ataque, como se
esperaba, sino **la tabla hash de peones y el historial de continuación**. Ambos son parámetros de
búsqueda que se pueden reducir; lo que hay que medir es cuánto Elo cuesta cada recorte.
