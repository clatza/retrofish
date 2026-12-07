---
date: 2026-12-07
authors:
  - clatza
categories:
  - Proyecto
  - Mediciones
---

# Fase 1: Stockfish 11 en PC, y la primera sorpresa

Primer paso técnico: compilar Stockfish 11 sin cambios y medir cuánto pide.

<!-- more -->

**Lo bueno:** compilé el mismo código para x86-64, para MIPS de 32 bits big-endian y para SH-4, y
los tres dan exactamente la misma firma en el `bench`: **5,156,767 nodos**. O sea, el motor es
portable tal cual a CPUs de la familia de la N64 y de la Dreamcast.

**La sorpresa:** con la tabla de transposición al mínimo (1 MB) y un solo hilo, el proceso ocupa
**42 MB**. Yo esperaba que el problema fueran las tablas de ataques (unos 850 KB), pero los que se
comen la memoria son la **tabla hash de peones (11.5 MB)** y el **historial de continuación (8 MB)**.

Eso cambia el plan: antes de la primera consola hay que hacer un "Stockfish 11 lite" con esas tablas
reducidas y medir cuánto Elo cuesta cada recorte. Detalle completo en la
[línea base](../../wiki/port/linea-base.md).
