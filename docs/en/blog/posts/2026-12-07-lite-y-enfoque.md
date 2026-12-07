---
date: 2026-12-07
authors:
  - clatza
categories:
  - Project
  - Measurements
---

# Stockfish 11 lite: from 42 MB to 6 MB with no Elo loss, and a wider scope

Two pieces of news on the same day.

<!-- more -->

**The lite version works.** I shrank the pawn hash table, the material table, the continuation
history and the transposition table. Result: the engine drops from ~42 MB to ~6 MB and, over 800
games against the original at 20,000 nodes per move, scores **0 ± 19 Elo**. The pawn and material
tables turned out to be pure caches: shrinking them does not change a single move. Where it does
start to hurt is the transposition table below 512 KB (−22 ± 20 Elo at 256 KB).
Details in [Stockfish 11 lite](../../wiki/port/lite.md).

**The project grows.** Retrofish is not only for 1990s consoles. Console chess games, handhelds
included, almost never used an engine like Stockfish. So Retrofish is two things: a playable Stockfish
port for each console, and a study of how well it plays on each. The limit: up to 64 MB of RAM, from
the Game Boy Advance to the original Xbox. See the [new scope](../../wiki/consolas/index.md).

Next up: the Dreamcast, first on an emulator and then on the real console.
