---
date: 2026-12-07
authors:
  - clatza
categories:
  - Dreamcast
  - Measurements
---

# Stockfish boots on Dreamcast (emulated)

Third try, and Stockfish 11 lite completed its first bench on an emulated Dreamcast: **159.6 seconds,
28,800 nodes per second**.

<!-- more -->

The first two attempts crashed as soon as the search began. The cause: KallistiOS threads start with
only a 32 KB stack, and Stockfish's recursive search needs several times that. Oddly, the standard
call to request a bigger stack exists in KallistiOS but does nothing. The fix was to use the system's
native thread-creation call.

One important item remains: the **bench signature does not match** the PC one (4,596,407 vs.
4,319,411 nodes). The engine plays, but it does not search exactly the same way, and a serious study
needs it to be identical. Version v4 adds diagnostics to find the position where the difference starts.

Full details, with screenshots, on the [Dreamcast page](../../wiki/consolas/dreamcast.md).
