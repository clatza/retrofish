# Evaluación clásica

Hasta la versión 11, Stockfish evaluaba las posiciones con una función **hecha a mano**: suma de
material, posición de las piezas, estructura de peones, seguridad del rey, movilidad y otros términos,
con pesos ajustados durante años mediante pruebas masivas.

Desde la versión 12 (2020) añadió una evaluación con red neuronal (**NNUE**).[^nnue]
Ver [Por qué la versión 11](version-11.md).

[^nnue]: Stockfish, «Introducing NNUE evaluation» (2020). <https://stockfishchess.org/blog/2020/introducing-nnue-evaluation/>
