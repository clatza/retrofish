---
date: 2026-12-07
authors:
  - clatza
categories:
  - Dreamcast
  - Mediciones
---

# Stockfish arranca en Dreamcast (en emulador)

Tercer intento, y Stockfish 11 lite completó su primer bench en una Dreamcast emulada: **159.6
segundos, 28,800 nodos por segundo**.

<!-- more -->

Los dos primeros intentos se cerraban en cuanto empezaba la búsqueda. La causa: los hilos de
KallistiOS nacen con solo 32 KB de pila, y la búsqueda recursiva de Stockfish necesita varias veces
eso. Lo curioso es que la función estándar para pedir una pila mayor existe en KallistiOS, pero no
hace nada. La solución fue usar la función nativa del sistema para crear hilos.

Queda un pendiente importante: la **firma del bench no coincide** con la de PC (4,596,407 contra
4,319,411 nodos). El motor juega, pero no busca exactamente igual, y para un estudio serio tiene que
ser idéntico. La versión v4 ya trae diagnóstico para encontrar en qué posición empieza la diferencia.

Todo el detalle, con capturas, está en la [página de Dreamcast](../../wiki/consolas/dreamcast.md).
