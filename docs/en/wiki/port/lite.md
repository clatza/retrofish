# Stockfish 11 lite

The [baseline](linea-base.md) showed Stockfish 11 takes 42 MB. The lite version shrinks the heaviest
tables without touching the engine's logic. Every cut is a build option in
[`engine/sf11/retrofish.h`](https://github.com/clatza/retrofish/blob/main/engine/sf11/retrofish.h);
with no options, the engine is identical to the original.

## Cuts

| Option | Original | Lite | Saved |
|---|---|---|---|
| `RF_PAWN_ENTRIES` (pawn hash) | 131,072 entries, 11.5 MB | 1,024 entries, 90 KB | 11.4 MB |
| `RF_MATERIAL_ENTRIES` (material hash) | 8,192 entries, 320 KB | 512 entries, 20 KB | 300 KB |
| `RF_SINGLE_CONTHIST` (continuation history) | 4 tables, 8 MB | 1 table, 2 MB | 6 MB |
| `RF_TT_KB` (transposition table) | 1 MB minimum | 512 KB | 512 KB |

Estimated lite footprint: about **6 MB** (code with standard library ~1.7 MB on SH-4, static data
1.2 MB, search thread 2.1 MB, hash tables ~0.6 MB).

## Elo cost

800 games per variant against original Stockfish 11, at **20,000 nodes per move**, one thread,
1 MB Hash for the original, random openings from the `8moves_v3` book
([official-stockfish/books](https://github.com/official-stockfish/books)), using
[fastchess](https://github.com/Disservin/fastchess). Script: [`tools/gauntlet.sh`](https://github.com/clatza/retrofish/blob/main/tools/gauntlet.sh).
Data: [`data/fase2`](https://github.com/clatza/retrofish/tree/main/data/fase2).

| Variant | Elo vs. original | Games (W-L-D) |
|---|---|---|
| Lite (all cuts, 512 KB TT) | **0 ± 19** | 284-284-232 |
| Single history only | −2 ± 20 | 284-289-227 |
| 256 KB TT only | −22 ± 20 | 260-310-230 |

The pawn and material tables are **pure caches**: shrinking them does not change a single move
(the `bench` signature is identical); at most it makes the engine slightly slower.

## Conclusions

- The lite version loses no measurable strength at 20,000 nodes per move.
- The limit is the transposition table: below 512 KB it starts costing Elo.
- At ~6 MB the engine already fits Dreamcast, PSP, PS2, GameCube and Xbox. N64 (4-8 MB), DS (4 MB)
  and the 2 MB-or-less consoles need further cuts.

!!! info "Validity"
    Fixed-node games on PC. They measure how the cuts affect search quality, not speed on each console.
