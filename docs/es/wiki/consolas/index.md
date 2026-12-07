# Consolas

## Criterio de alcance

Retrofish cubre consolas caseras y portátiles con **hasta 64 MB de RAM principal**: en la práctica,
hasta la sexta generación y las portátiles hasta la PSP. A partir de PlayStation 3 y Xbox 360
(256-512 MB, CPU multinúcleo de más de 3 GHz) el hardware es de clase PC y un port ya no dice nada
nuevo; si acaso, una de ellas se usará como punto de referencia superior.

Cada consola se prueba en dos partes: **primero en emulador y después en hardware real**, con
capturas o video de ambos. Cada medición indica de cuál salió.

## Consolas caseras

| Consola | Año | CPU | RAM principal | Toolchain | Estado |
|---|---|---|---|---|---|
| [Dreamcast](dreamcast.md) | 1998 | Hitachi SH-4, 200 MHz | 16 MB | KallistiOS | Primera (hardware disponible) |
| [Nintendo 64](nintendo-64.md) | 1996 | NEC VR4300 (MIPS, 64 bits), 93.75 MHz | 4 MB (8 MB con Expansion Pak) | libdragon | Segunda |
| [PlayStation](playstation.md) | 1994 | MIPS R3000A, 33.8 MHz | 2 MB | PSn00bSDK | Pendiente |
| [Sega Saturn](sega-saturn.md) | 1994 | 2× Hitachi SH-2, 28.6 MHz | 2 MB | libyaul / Jo Engine | Pendiente |
| PlayStation 2 | 2000 | Emotion Engine (MIPS R5900), 295 MHz | 32 MB | ps2sdk | Pendiente |
| GameCube | 2001 | IBM Gekko (PowerPC), 486 MHz | 24 MB | devkitPPC / libogc | Pendiente |
| Xbox | 2001 | Intel Pentium III, 733 MHz | 64 MB | nxdk | Pendiente |

## Portátiles

| Consola | Año | CPU | RAM principal | Toolchain | Estado |
|---|---|---|---|---|---|
| Game Boy Advance | 2001 | ARM7TDMI, 16.8 MHz | 256 KB + 32 KB | devkitARM | Pendiente (el reto extremo) |
| Nintendo DS | 2004 | ARM946E-S, 67 MHz | 4 MB | devkitARM / BlocksDS | Pendiente |
| PSP | 2004 | Allegrex (MIPS), 333 MHz | 32 MB (64 MB en modelos posteriores) | pspsdk | Pendiente |

## Fuera de alcance

| Consola | Motivo |
|---|---|
| Super Nintendo y anteriores | 65C816 a 3.58 MHz y 128 KB: sin compilador C++ práctico |
| PlayStation 3, Xbox 360 y posteriores | Hardware de clase PC; solo como posible referencia |

!!! warning "Por verificar"
    Cifras tomadas de especificaciones públicas. Se confirmarán con la documentación de cada SDK.
