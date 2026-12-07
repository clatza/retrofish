# Dreamcast

| | |
|---|---|
| CPU | Hitachi SH-4 at 200 MHz, with floating-point unit |
| Main RAM | 16 MB |
| Toolchain | KallistiOS v2.1.1 + GCC 14.2 (sh-elf), see [`tools/dc-toolchain.sh`](https://github.com/clatza/retrofish/blob/main/tools/dc-toolchain.sh) |
| Emulator | Flycast |
| Real hardware | DreamShell, loaded from SD card |

## Chess game

`retrofish-ajedrez` is the full game: Stockfish 11 lite with its own 640×480 graphical interface.
The interface is shared by every console (the repository's `ui/` folder): it draws into a memory
buffer, and each console only provides input and the copy to the screen.

Since v2 the interface is Retrofish's **base template**: the same design, menus and settings will
be reused on the other consoles.

- **Title screen** with the fish, console, author and repository; **credits** with Retrofish,
  Stockfish 11 (GPLv3, its authors) and the DejaVu font.
- **Modes:** play as white, play as black, and demo (the engine against itself).
- **Benchmark** (since v3): Stockfish's standard bench inside the game (46 positions at depth 13),
  with nodes, time, nodes per second and a check of the 4,319,411 signature. Time counts only the
  searches, and the screen is redrawn only when the position changes.
- **Strength set by Elo**, in steps of 50 from 1350 to 2850, plus "max" (unlimited). The chosen
  Elo is always shown in the panel.
- **Options:** colour theme (Retrofish, Wood, Ocean, Grey, Console), show legal moves,
  coordinates, evaluation, promotion by choice or always queen, language (Spanish/English) and
  flip board. None costs performance: they only change colours or what is drawn, and the screen is
  redrawn only when something changes.
- **Controls:** D-pad or stick moves the cursor, A picks and moves, B drops the piece,
  X takes back, Y flips the board, START opens the menu.
- **Game:** legal moves marked, last move highlighted, king in check in red, move list in
  algebraic notation, evaluation, node count while thinking, detection of mate, stalemate,
  50 moves, threefold repetition and insufficient material.
- **Graphics:** pixel-art pieces generated from DejaVu Sans chess glyphs (free licence) and the logo
  fish; the queen was drawn by hand. Generator: `tools/ui_recursos.py`.

Strength uses Stockfish's `UCI_Elo` plus a per-move node budget growing from 5,000 (1350) to
240,000 (max). That Elo is Stockfish's nominal calibration, not a Retrofish measurement: the real
Elo on each console will be measured separately. At about 28,700 nodes per second on Dreamcast,
"max" thinks for about 8 seconds per move.

Preview rendered on PC with the same interface code (not an emulator screenshot):

![Title screen](../../assets/capturas/ui-vista-previa-portada.png)
![Menu with Elo](../../assets/capturas/ui-vista-previa-elo-1850.png)
![Options (Ocean theme)](../../assets/capturas/ui-vista-previa-opciones.png)
![Credits](../../assets/capturas/ui-vista-previa-creditos.png)
![Benchmark](../../assets/capturas/ui-vista-previa-rendimiento.png)
![Game](../../assets/capturas/ui-vista-previa-partida.png)
![Demo ending in mate](../../assets/capturas/ui-vista-previa-mate.png)

| Version | Changes | Result |
|---|---|---|
| v1 | First version of the game | Tested by Alejandro in Flycast: fine overall |
| v2 | Base template: title screen, credits, adjustable Elo, options and themes | Works in Flycast (macOS) |
| v3 | Benchmark in the menu ("Benchmark"); first version for sharing | Correct signature on PC; works in Flycast (macOS). Published as release v0.1.0 |

## Benchmark

Program: [`platform/dreamcast`](https://github.com/clatza/retrofish/tree/main/platform/dreamcast).
It runs Stockfish's standard `bench` (46 positions, depth 13) with the [lite](../port/lite.md)
configuration and shows the result on screen. Distributed as `.cdi` (Flycast, ODE or CD-R) and as
`.elf`/`.bin` (DreamShell).

### Results

| Date | Version | Where | Time | Nodes | NPS | Signature |
|---|---|---|---|---|---|---|
| 2026-12-07 | v3 | Flycast (emulator) | 159.6 s | 4,596,407 | 28,800 | Different (expected 4,319,411) |
| 2026-12-07 | v4 | Flycast (emulator) | 159.6 s | 4,596,407 | 28,798 | Different; diverges from position 1 (185,030 vs 85,102) |
| — | — | Real console | Pending | | | |

![Bench v3 result on Flycast](../../assets/capturas/dc-flycast-bench-resultado-v3.png)

!!! warning "Different signature: under investigation"
    The engine completes the bench but visits more nodes than on PC. Until the signature matches, NPS
    is indicative only and will not be used to estimate Elo.

    **Ruled out on PC:** 32-bit `double` (built on PC replacing `double` with `float`: same signature),
    GCC 14 with KallistiOS flags (same signature), uninitialized memory (glibc `perturb`: same
    signature) and threaded TT clearing (v4: same nodes on Dreamcast). v5 checks values on the console
    that must be identical on any platform.

    v5 showed move generation (perft) and Zobrist keys are identical, but the **static evaluation**
    is not: the problem is in the evaluation, not the search.

    ![v5 diagnostics on Flycast](../../assets/capturas/dc-flycast-diag-v5.png)

    v6 isolated the difference: only the **bishops** term changes, by an exact multiple of the
    "bishop with pawns on its own colour" penalty (`BishopPawns`).

    ![v6 diagnostics on Flycast](../../assets/capturas/dc-flycast-diag-v6.png)

    In v7 the evaluation and signature match PC, even though the engine objects are the same as v6.

    ![v7 diagnostics on Flycast](../../assets/capturas/dc-flycast-diag-v7.png)
    ![v7 result on Flycast](../../assets/capturas/dc-flycast-bench-resultado-v7.png)

    Re-running v6 with the same Flycast settings also matches PC. The engine had no bug: the
    v3 to v6 difference came from the emulator. Those runs used Flycast on Windows; v7 and the
    re-run used Flycast on macOS. Methodology lesson: always record the emulator
    version and settings for every run.

    ![v6 re-run on Flycast](../../assets/capturas/dc-flycast-diag-v6-repetir.png)

## Problems found

### 1. Stack overflow (v1 and v2)

KallistiOS threads start with a **32 KB stack** and the main thread has 64 KB. Stockfish's search is
recursive: on PC the bench needs between 128 and 256 KB. The program crashed as soon as it started
searching ("SH4 exception" in Flycast).

v2 requested a 2 MB stack with `pthread_attr_setstacksize()`, but in KallistiOS v2.1.1 that function
**does nothing**, and the error remained ("Thread stack underrun" assertion):

![Stack error on Flycast (v2)](../../assets/capturas/dc-flycast-crash-pila.png)

**Fix (v3):** create threads with the native `thd_create_ex()` call (2 MB for search) and run the app
on its own 256 KB thread. `RF_KOS_THREADS` option in the engine.

## Benchmark version history

| Version | Change | Result |
|---|---|---|
| v1 | First build | Crashes when searching (32 KB stack) |
| v2 | Stack via pthreads | Same: the call is a no-op in KOS |
| v3 | Native KOS threads | Completes the bench; different signature |
| v4 | Single-thread TT clear + per-position diagnostics | Same nodes as v3: the TT was not the cause. 44 of 46 positions differ |
| v5 | Portability diagnostics (options, perft, evaluation, Zobrist) | Options, perft and Zobrist identical; **static evaluation differs** (sum 8,018 vs 8,335) |
| v6 | Term-by-term evaluation comparison against PC | 18 of 44 positions differ; **only the bishops term** (the same-colour pawn penalty overcounts for light-squared bishops) |
| v7 | Isolated test of `pawns_on_same_color_squares` and the `PopCnt16` table | **Correct signature: 4,319,411**, 0 differing positions, 150.2 s, 28,749 NPS. The engine objects are identical to v6 (only `main.cpp` changed), |
| v6 (re-run) | Same v6, rebuilt, same settings as v7 | **Correct evaluation** (0 of 44 differ, sum 8,335). Conclusion: the code had no bug; the difference came from Flycast on **Windows** (v3 to v6); on **macOS** (v7 and re-run) everything matches. To be confirmed on real hardware |
