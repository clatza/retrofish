# Search

Stockfish searches with **alpha-beta** over a game tree, with many enhancements on top: iterative
deepening, a transposition table, null-move pruning, late move reductions (LMR) and quiescence search,
among others.[^search]

The basic speed metric of an engine is **nodes per second (NPS)**: how many positions it visits per
second. In Retrofish, each console's NPS is the starting point for estimating its Elo
(see [Elo measurement](../metodologia/medicion-elo.md)).

[^search]: Chess Programming Wiki, "Search". <https://www.chessprogramming.org/Search>
