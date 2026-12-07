# Stockfish

Stockfish es un motor de ajedrez libre (GPLv3), uno de los más fuertes del mundo. Nació en 2008 a partir
de Glaurung, de Tord Romstad, y hoy lo desarrolla una comunidad abierta.[^cpw]

Un motor de ajedrez tiene tres piezas principales:

1. **[Representación del tablero](bitboards.md):** cómo se guarda la posición en memoria.
2. **[Búsqueda](busqueda.md):** cómo explora las jugadas posibles.
3. **[Evaluación](evaluacion.md):** cómo decide si una posición es buena o mala.

Para Retrofish usamos la [versión 11](version-11.md).

[^cpw]: Chess Programming Wiki, «Stockfish». <https://www.chessprogramming.org/Stockfish>
