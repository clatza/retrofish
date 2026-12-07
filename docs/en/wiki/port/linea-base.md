# PC baseline

Before touching a console we need to know what Stockfish 11 needs out of the box. Measured on
7 December 2026 with the official `sf_11` tag, one thread, a 1 MB transposition table (the minimum)
and the default `bench`. Script: [`tools/baseline.sh`](https://github.com/clatza/retrofish/blob/main/tools/baseline.sh).

## Bench signature

| Platform | How it ran | Nodes | NPS |
|---|---|---|---|
| x86-64 (Xeon 2.3 GHz) | Native | 5,156,767 | 2,070,990 |
| 32-bit big-endian MIPS | GCC cross-compiler + qemu-mips | 5,156,767 | Not meaningful (emulated) |
| Hitachi SH-4 | GCC cross-compiler + qemu-sh4 | 5,156,767 | Not meaningful (emulated) |

Node counts match on all three. This confirms Stockfish 11 performs exactly the same search on a
32-bit big-endian CPU (like the N64's) and on the SH family (Dreamcast and, through its SH-2
predecessor, Saturn). NPS under qemu does not reflect the real console and will not be used.

## Memory

| Component | Size | Notes |
|---|---|---|
| Code (x86-64) | 336 KB | `text` section |
| Static data | 1.2 MB | `bss` section |
| ↳ Rook magic table | 800 KB | `RookTable` |
| ↳ Bishop magic table | 41 KB | `BishopTable` |
| ↳ Cuckoo, PopCnt16, LineBB, KPK tables, etc. | ~250 KB | |
| Continuation history (per thread) | 8 MB | `continuationHistory[2][2]`, four 2 MB tables |
| Pawn hash table (per thread) | 11.5 MB | 131,072 entries of 88 bytes |
| Material hash table (per thread) | 320 KB | 8,192 entries of 40 bytes |
| Transposition table | 1 MB | Minimum allowed |
| **Measured resident memory** | **42 MB** | Whole process |

The identified components add up to about 23 MB; the rest of the 42 MB measured (search thread
stack, libraries, etc.) is still to be broken down.

## What it means for the consoles

Stock Stockfish 11 needs about **20 times a PlayStation's RAM** and more than twice a Dreamcast's.
The two biggest consumers are not the attack tables, as expected, but **the pawn hash table and the
continuation history**. Both are search parameters that can shrink; what must be measured is how
much Elo each cut costs.
