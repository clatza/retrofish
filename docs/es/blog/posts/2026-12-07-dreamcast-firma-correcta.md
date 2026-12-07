---
date: 2026-12-07
authors:
  - clatza
categories:
  - Dreamcast
  - Mediciones
---

# Dreamcast: la firma ya coincide, y el culpable era el emulador

Desde la v3, el bench en Dreamcast terminaba con una firma distinta a la de PC (4,596,407 nodos en
lugar de 4,319,411). Como la firma de nodos debe ser idéntica en cualquier máquina, eso indicaba
que algo se calculaba distinto.

<!-- more -->

## Cómo se acorraló

- **v4:** descartó el borrado de la tabla de transposición en varios hilos.
- **v5:** la generación de jugadas (perft) y las claves Zobrist eran idénticas, pero la suma de
  evaluaciones estáticas no (8,018 contra 8,335).
- **v6:** comparando término por término, solo difería el de **alfiles**, y por un múltiplo exacto
  de la penalización por peones en el mismo color del alfil.
- **v7:** una prueba aislada de ese cálculo dio exactamente lo mismo que en PC, y el bench completo
  dio la firma correcta: **4,319,411 nodos en 150.2 s (28,749 nodos/s)**.

## La pista clave

Los objetos del motor de la v7 eran idénticos a los de la v6. Al repetir la v6 sin cambios, también
coincidió con PC. La diferencia: las pruebas v3 a v6 se corrieron en **Flycast para Windows** y la
v7 y la repetición en **Flycast para macOS**. El código de Stockfish no tenía ningún error; el
emulador de Windows probablemente ejecutaba mal alguna instrucción del SH-4 en ese cálculo.

## Lo que cambia

- La metodología ahora exige anotar el emulador, su versión, el sistema anfitrión y la
  configuración de CPU en cada prueba.
- La consola real será el árbitro final.

Detalle completo en la [wiki de Dreamcast](../../wiki/consolas/dreamcast.md).
