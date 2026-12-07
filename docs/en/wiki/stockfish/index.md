# Stockfish

Stockfish is a free (GPLv3) chess engine and one of the strongest in the world. It started in 2008 from
Tord Romstad's Glaurung and is now developed by an open community.[^cpw]

A chess engine has three main parts:

1. **[Board representation](bitboards.md):** how the position is stored in memory.
2. **[Search](busqueda.md):** how it explores possible moves.
3. **[Evaluation](evaluacion.md):** how it decides whether a position is good or bad.

Retrofish uses [version 11](version-11.md).

[^cpw]: Chess Programming Wiki, "Stockfish". <https://www.chessprogramming.org/Stockfish>
