# Bitboards

Stockfish represents the board with **bitboards**: 64-bit integers where each bit is a square.
There is one bitboard per piece type and color, and chess questions (which squares a bishop attacks,
which pawns are blocked) become fast logical operations (AND, OR, shifts).

## Magic bitboards

For sliding pieces (rook, bishop, queen), Stockfish uses *magic bitboards*: precomputed tables that
give a piece's attacks from its blockers using one multiplication and one shift.[^magic]

## Why it matters on retro consoles

- **Memory.** The attack tables take on the order of 850 KB (the rook table is the largest). On consoles
  with 2 MB of RAM that is almost half the memory.
- **32-bit CPUs.** On PlayStation and Saturn every 64-bit operation becomes several 32-bit ones.
  The Nintendo 64 does have 64-bit registers.

!!! warning "To verify"
    The exact table sizes will be measured by building Stockfish 11 on PC (project phase 1).

[^magic]: Chess Programming Wiki, "Magic Bitboards". <https://www.chessprogramming.org/Magic_Bitboards>
