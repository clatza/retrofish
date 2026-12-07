---
hide:
  - navigation
  - toc
---

<div class="rf-hero" markdown>
![Retrofish](assets/logo.svg)

# Retrofish

**Stockfish on retro consoles: a game to play and a study to measure.**
</div>

Retrofish is two things at once:

- **A Stockfish port for consoles.** A playable chess game, with its own interface, for each console:
  the world's strongest engine on machines whose chess games never used it.
- **An open study.** How much speed and playing strength (Elo) Stockfish 11 reaches on each machine,
  and how much better it plays than that same console's commercial chess games.

The scope is home and handheld consoles with up to 64 MB of RAM: from the Game Boy Advance to the
original Xbox, through N64, PlayStation, Dreamcast and PSP ([full criterion](wiki/consolas/index.md)).
Every port is shown on an emulator and on real hardware.

Everything is documented here: how Stockfish works, how each console works, every porting decision,
every measurement and every publication with its DOI.

<div class="grid cards" markdown>

-   **[Wiki](wiki/index.md)**

    Reference knowledge: the engine, the hardware, the methodology.

-   **[Log](blog/index.md)**

    The project diary: progress, problems and results as they happen.

-   **[Publications](publicaciones.md)**

    Papers, code releases and datasets, each with its DOI.

</div>

## Status

| Stage | Status |
|---|---|
| [PC baseline](wiki/port/linea-base.md) | Done: 42 MB, identical bench signature on x86-64, MIPS and SH-4 |
| [Stockfish 11 lite](wiki/port/lite.md) | Done: ~6 MB, 0 ± 19 Elo vs. the original |
| [Dreamcast](wiki/consolas/dreamcast.md) | In progress: runs on Flycast (28,800 NPS); signature to fix; real console pending |
| Nintendo 64 | Pending |
| Other consoles | Pending |

## Support the project

Retrofish is free and open. If you like it and want it to keep growing, you can support it with a
donation:

[:fontawesome-solid-heart: Donate with GitHub Sponsors](https://github.com/sponsors/clatza){ .md-button .md-button--primary }

!!! note "Independent project"
    Retrofish is not an official Stockfish project and is not affiliated with its authors.
    Stockfish is free software under the GPLv3 license.
