---
date: 2026-12-07
authors:
  - clatza
categories:
  - Dreamcast
  - Measurements
---

# Dreamcast: the signature now matches, and the emulator was to blame

Since v3, the Dreamcast bench ended with a different signature from PC (4,596,407 nodes instead of
4,319,411). The node signature must be identical on every machine, so something was being computed
differently.

<!-- more -->

## Narrowing it down

- **v4:** ruled out clearing the transposition table across threads.
- **v5:** move generation (perft) and Zobrist keys were identical, but the sum of static
  evaluations was not (8,018 vs 8,335).
- **v6:** a term-by-term comparison showed only the **bishops** term differed, by an exact multiple
  of the same-colour pawn penalty.
- **v7:** an isolated test of that calculation matched PC exactly, and the full bench gave the
  correct signature: **4,319,411 nodes in 150.2 s (28,749 nodes/s)**.

## The key clue

The v7 engine objects were identical to v6. Re-running v6 unchanged also matched PC. The
difference: v3 to v6 ran on **Flycast for Windows**, while v7 and the re-run used **Flycast for
macOS**. Stockfish's code had no bug; the Windows emulator most likely mis-executed some SH-4 instruction in
that calculation.

## What changes

- The methodology now requires recording the emulator, its version, the host system and the CPU
  setting for every run.
- Real hardware will be the final judge.

Full details on the [Dreamcast wiki page](../../wiki/consolas/dreamcast.md).
