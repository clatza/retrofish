# Medición de Elo

Jugar miles de partidas en una consola real es impráctico, así que el Elo se estima por
**equivalencia de nodos**.

1. **Velocidad.** Correr el `bench` de Stockfish en la consola: nodos por segundo (NPS) y número total
   de nodos. El número de nodos debe coincidir con la versión de PC; si no, el port tiene un error.
2. **Nodos por jugada.** Para un control de tiempo dado, $N = \text{NPS} \times t$.
3. **Torneos en PC.** Stockfish 11 limitado a $N$ nodos por jugada contra motores con Elo conocido
   (lista CCRL), con fastchess o cutechess-cli.
4. **Cálculo.** Elo e intervalos de confianza con Ordo o BayesElo.
5. **Validación.** Algunas partidas reales en consola deben reproducir las jugadas del PC limitado por nodos.
6. **Comparación histórica.** Partidas contra los juegos de ajedrez comerciales de cada consola.
