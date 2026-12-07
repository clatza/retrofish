---
date: 2026-12-07
authors:
  - clatza
categories:
  - Proyecto
  - Mediciones
---

# Stockfish 11 lite: de 42 MB a 6 MB sin perder Elo, y un enfoque más amplio

Dos noticias del mismo día.

<!-- more -->

**La versión lite funciona.** Reduje la tabla hash de peones, la de material, el historial de
continuación y la tabla de transposición. Resultado: el motor baja de ~42 MB a ~6 MB y, en 800
partidas contra el original a 20,000 nodos por jugada, queda **0 ± 19 Elo**. Las tablas de peones y
de material resultaron ser cachés puras: reducirlas no cambia ni una jugada. Donde sí empieza a
doler es la tabla de transposición por debajo de 512 KB (−22 ± 20 Elo con 256 KB).
Detalles en [Stockfish 11 lite](../../wiki/port/lite.md).

**El proyecto crece.** Retrofish no es solo para consolas de los 90. Los juegos de ajedrez de las
consolas, portátiles incluidas, casi nunca usaron un motor como Stockfish. Así que Retrofish es dos
cosas: un port jugable de Stockfish para cada consola, y el estudio de cuánto juega en cada una.
El límite: hasta 64 MB de RAM, de la Game Boy Advance a la Xbox original. Ver el
[nuevo alcance](../../wiki/consolas/index.md).

Lo siguiente: la Dreamcast, primero en emulador y luego en la consola real.
