# Elo measurement

Playing thousands of games on a real console is impractical, so Elo is estimated by
**node equivalence**.

1. **Speed.** Run Stockfish's `bench` on the console: nodes per second (NPS) and total node count.
   The node count must match the PC build; if it does not, the port has a bug.
2. **Nodes per move.** For a given time control, $N = \text{NPS} \times t$.
3. **PC tournaments.** Stockfish 11 limited to $N$ nodes per move against engines with known Elo
   (CCRL list), using fastchess or cutechess-cli.
4. **Calculation.** Elo and confidence intervals with Ordo or BayesElo.
5. **Validation.** A few real games on the console must reproduce the moves of the node-limited PC build.
6. **Historical comparison.** Games against each console's commercial chess titles.
