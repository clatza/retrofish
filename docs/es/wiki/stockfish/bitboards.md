# Bitboards

Stockfish representa el tablero con **bitboards**: enteros de 64 bits donde cada bit es una casilla.
Hay un bitboard por tipo de pieza y color, y las operaciones de ajedrez (qué casillas ataca un alfil,
qué peones están bloqueados) se vuelven operaciones lógicas rápidas (AND, OR, desplazamientos).

## Magic bitboards

Para las piezas deslizantes (torre, alfil, dama), Stockfish usa *magic bitboards*: tablas precalculadas
que dan los ataques de una pieza a partir de las piezas que la bloquean, con una multiplicación y un
desplazamiento.[^magic]

## Por qué importa en consolas retro

- **Memoria.** Las tablas de ataques ocupan del orden de 850 KB (la de torres es la mayor). En consolas
  con 2 MB de RAM eso es casi la mitad de la memoria.
- **CPU de 32 bits.** En PlayStation y Saturn cada operación de 64 bits se convierte en varias de 32.
  La Nintendo 64 sí tiene registros de 64 bits.

!!! warning "Por verificar"
    El tamaño exacto de las tablas se medirá compilando Stockfish 11 en PC (fase 1 del proyecto).

[^magic]: Chess Programming Wiki, «Magic Bitboards». <https://www.chessprogramming.org/Magic_Bitboards>
