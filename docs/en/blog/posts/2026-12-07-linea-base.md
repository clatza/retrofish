---
date: 2026-12-07
authors:
  - clatza
categories:
  - Project
  - Measurements
---

# Phase 1: Stockfish 11 on PC, and the first surprise

First technical step: build Stockfish 11 unchanged and measure what it needs.

<!-- more -->

**The good part:** I built the same code for x86-64, 32-bit big-endian MIPS and SH-4, and all three
give exactly the same `bench` signature: **5,156,767 nodes**. The engine ports as-is to CPUs from
the N64 and Dreamcast families.

**The surprise:** with the transposition table at its minimum (1 MB) and a single thread, the process
takes **42 MB**. I expected the attack tables (about 850 KB) to be the problem, but the real memory
hogs are the **pawn hash table (11.5 MB)** and the **continuation history (8 MB)**.

That changes the plan: before the first console we need a "Stockfish 11 lite" with those tables
shrunk, measuring how much Elo each cut costs. Full details in the [baseline](../../wiki/port/linea-base.md).
