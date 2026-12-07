# Consoles

## Scope criterion

Retrofish covers home and handheld consoles with **up to 64 MB of main RAM**: in practice, up to the
sixth generation and handhelds up to the PSP. From PlayStation 3 and Xbox 360 on (256-512 MB,
multi-core CPUs above 3 GHz) the hardware is PC-class and a port says nothing new; at most, one of
them may serve as an upper reference point.

Every console is tested in two parts: **first on an emulator, then on real hardware**, with
screenshots or video of both. Every measurement states which one it came from.

## Home consoles

| Console | Year | CPU | Main RAM | Toolchain | Status |
|---|---|---|---|---|---|
| [Dreamcast](dreamcast.md) | 1998 | Hitachi SH-4, 200 MHz | 16 MB | KallistiOS | First (hardware available) |
| [Nintendo 64](nintendo-64.md) | 1996 | NEC VR4300 (MIPS, 64-bit), 93.75 MHz | 4 MB (8 MB with Expansion Pak) | libdragon | Second |
| [PlayStation](playstation.md) | 1994 | MIPS R3000A, 33.8 MHz | 2 MB | PSn00bSDK | Pending |
| [Sega Saturn](sega-saturn.md) | 1994 | 2× Hitachi SH-2, 28.6 MHz | 2 MB | libyaul / Jo Engine | Pending |
| PlayStation 2 | 2000 | Emotion Engine (MIPS R5900), 295 MHz | 32 MB | ps2sdk | Pending |
| GameCube | 2001 | IBM Gekko (PowerPC), 486 MHz | 24 MB | devkitPPC / libogc | Pending |
| Xbox | 2001 | Intel Pentium III, 733 MHz | 64 MB | nxdk | Pending |

## Handhelds

| Console | Year | CPU | Main RAM | Toolchain | Status |
|---|---|---|---|---|---|
| Game Boy Advance | 2001 | ARM7TDMI, 16.8 MHz | 256 KB + 32 KB | devkitARM | Pending (the extreme challenge) |
| Nintendo DS | 2004 | ARM946E-S, 67 MHz | 4 MB | devkitARM / BlocksDS | Pending |
| PSP | 2004 | Allegrex (MIPS), 333 MHz | 32 MB (64 MB on later models) | pspsdk | Pending |

## Out of scope

| Console | Reason |
|---|---|
| Super Nintendo and earlier | 65C816 at 3.58 MHz and 128 KB: no practical C++ compiler |
| PlayStation 3, Xbox 360 and later | PC-class hardware; at most a reference point |

!!! warning "To verify"
    Figures from public specifications. They will be confirmed against each SDK's documentation.
