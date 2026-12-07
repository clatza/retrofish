# Por qué la versión 11

Stockfish 11 (enero de 2020) es la última versión que usa solo la evaluación clásica.

| Criterio | Stockfish 11 | Stockfish 12 en adelante |
|---|---|---|
| Evaluación | Hecha a mano | Red neuronal NNUE |
| Memoria extra para la evaluación | Mínima | La red ocupa del orden de decenas de MB |
| Instrucciones vectoriales (SIMD) | No necesarias | Muy recomendables |

Las consolas de Retrofish tienen entre 256 KB y 64 MB de RAM y, salvo excepciones como la Xbox,
no tienen instrucciones SIMD útiles para NNUE, así que la versión 11 es la opción realista.

!!! warning "Por verificar"
    Confirmar el tamaño de la red de Stockfish 12 en sus notas de versión antes de citarlo.
