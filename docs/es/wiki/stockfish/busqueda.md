# Búsqueda

Stockfish busca con **alfa-beta** sobre un árbol de jugadas, con muchas mejoras encima:
profundización iterativa, tabla de transposición, poda de jugadas nulas, reducciones de jugadas tardías
(LMR) y búsqueda de quietud, entre otras.[^search]

La medida básica de velocidad de un motor es **nodos por segundo (NPS)**: cuántas posiciones visita
por segundo. En Retrofish, el NPS de cada consola es la cifra de partida para estimar su Elo
(ver [Medición de Elo](../metodologia/medicion-elo.md)).

[^search]: Chess Programming Wiki, «Search». <https://www.chessprogramming.org/Search>
