---
hide:
  - navigation
  - toc
---

<div class="rf-hero" markdown>
![Retrofish](assets/logo.svg)

# Retrofish

**Stockfish en consolas retro: un juego para jugar y un estudio para medir.**
</div>

Retrofish son dos cosas a la vez:

- **Un port de Stockfish para consolas.** Un juego de ajedrez jugable, con interfaz propia, para cada
  consola: el motor más fuerte del mundo donde sus juegos de ajedrez nunca lo usaron.
- **Un estudio abierto.** Cuánta velocidad y fuerza de juego (Elo) alcanza Stockfish 11 en cada
  máquina, y cuánto mejor juega que los juegos de ajedrez comerciales de esa misma consola.

El alcance son consolas caseras y portátiles con hasta 64 MB de RAM: de la Game Boy Advance a la
Xbox original, pasando por N64, PlayStation, Dreamcast y PSP
([criterio completo](wiki/consolas/index.md)). Cada port se muestra en emulador y en hardware real.

Todo se documenta aquí: cómo funciona Stockfish, cómo funciona cada consola, cada decisión del port,
cada medición y cada publicación con su DOI.

<div class="grid cards" markdown>

-   **[Wiki](wiki/index.md)**

    Conocimiento de referencia: el motor, el hardware, la metodología.

-   **[Bitácora](blog/index.md)**

    El diario del proyecto: avances, problemas y resultados conforme ocurren.

-   **[Publicaciones](publicaciones.md)**

    Artículos, versiones del código y datos, cada uno con su DOI.

</div>

## Estado

| Etapa | Estado |
|---|---|
| [Línea base en PC](wiki/port/linea-base.md) | Hecha: 42 MB, firma de bench idéntica en x86-64, MIPS y SH-4 |
| [Stockfish 11 lite](wiki/port/lite.md) | Hecha: ~6 MB, 0 ± 19 Elo contra el original |
| [Dreamcast](wiki/consolas/dreamcast.md) | En curso: corre en Flycast (28,800 NPS); firma por corregir; consola real pendiente |
| Nintendo 64 | Pendiente |
| Resto de consolas | Pendiente |

## Apoya el proyecto

Retrofish es gratuito y libre. Si te gusta y quieres que siga creciendo, puedes apoyarlo con un
donativo:

[:fontawesome-solid-heart: Donar con GitHub Sponsors](https://github.com/sponsors/clatza){ .md-button .md-button--primary }

!!! note "Proyecto independiente"
    Retrofish no es un proyecto oficial de Stockfish ni está afiliado a sus autores.
    Stockfish es software libre bajo licencia GPLv3.
