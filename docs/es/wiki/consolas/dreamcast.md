# Dreamcast

| | |
|---|---|
| CPU | Hitachi SH-4 a 200 MHz, con unidad de punto flotante |
| RAM principal | 16 MB |
| Toolchain | KallistiOS v2.1.1 + GCC 14.2 (sh-elf), ver [`tools/dc-toolchain.sh`](https://github.com/clatza/retrofish/blob/main/tools/dc-toolchain.sh) |
| Emulador | Flycast |
| Hardware real | DreamShell, carga desde tarjeta SD |

## Juego de ajedrez

`retrofish-ajedrez` es el juego completo: Stockfish 11 lite con una interfaz gráfica propia a
640×480. La interfaz es común a todas las consolas (carpeta `ui/` del repositorio): dibuja en un
búfer de memoria y cada consola solo aporta el control y la copia a pantalla.

Desde la v2 la interfaz es la **plantilla base** de Retrofish: el mismo diseño, menús y ajustes
servirán para las demás consolas.

- **Portada** con el pez, la consola, el autor y el repositorio; **créditos** con Retrofish,
  Stockfish 11 (GPLv3, sus autores) y la fuente DejaVu.
- **Modos:** jugar con blancas, jugar con negras y demostración (el motor contra sí mismo).
- **Rendimiento** (desde v3): el benchmark estándar de Stockfish dentro del juego (46 posiciones a
  profundidad 13), con nodos, tiempo, nodos por segundo y comprobación de la firma 4,319,411. El
  tiempo cuenta solo las búsquedas, y la pantalla se redibuja solo al cambiar de posición.
- **Fuerza ajustable por Elo**, de 50 en 50 entre 1350 y 2850, más «máx.» (sin límite). El Elo
  elegido se ve siempre en el panel.
- **Opciones:** tema de colores (Retrofish, Madera, Océano, Grises, Consola), ver jugadas legales,
  coordenadas, evaluación, coronar eligiendo pieza o siempre a dama, idioma (español/inglés) y
  girar el tablero. Ninguna cuesta rendimiento: solo cambian colores o qué se dibuja, y la pantalla
  se redibuja únicamente cuando algo cambia.
- **Controles:** cruceta o palanca para mover el cursor, A elegir y mover, B soltar la pieza,
  X deshacer, Y girar el tablero, START menú.
- **Partida:** jugadas legales marcadas, última jugada resaltada, rey en jaque en rojo, lista de
  jugadas en notación algebraica, evaluación, nodos mientras piensa, detección de mate, ahogado,
  50 jugadas, triple repetición y material insuficiente.
- **Gráficos:** piezas en pixel art generadas desde los glifos de ajedrez de DejaVu Sans (licencia
  libre) y el pez del logo; la dama se dibujó a mano. Generador: `tools/ui_recursos.py`.

La fuerza usa `UCI_Elo` de Stockfish más un presupuesto de nodos por jugada que crece de 5,000
(1350) a 240,000 (máx.). Ese Elo es la calibración nominal de Stockfish, no una medición de
Retrofish: el Elo real en cada consola se medirá aparte. Con unos 28,700 nodos por segundo en
Dreamcast, «máx.» piensa unos 8 segundos por jugada.

Vista previa generada en PC con el mismo código de la interfaz (no es captura del emulador):

![Portada](../../assets/capturas/ui-vista-previa-portada.png)
![Menú con Elo](../../assets/capturas/ui-vista-previa-elo-1850.png)
![Opciones (tema Océano)](../../assets/capturas/ui-vista-previa-opciones.png)
![Créditos](../../assets/capturas/ui-vista-previa-creditos.png)
![Rendimiento](../../assets/capturas/ui-vista-previa-rendimiento.png)
![Partida](../../assets/capturas/ui-vista-previa-partida.png)
![Demostración terminada en mate](../../assets/capturas/ui-vista-previa-mate.png)

| Versión | Cambios | Resultado |
|---|---|---|
| v1 | Primera versión del juego | Probada por Alejandro en Flycast: bien en general |
| v2 | Plantilla base: portada, créditos, Elo ajustable, opciones y temas | Funciona en Flycast (macOS) |
| v3 | Benchmark dentro del menú («Rendimiento»); primera versión para compartir | Firma correcta en PC; funciona en Flycast (macOS). Publicada como release v0.1.0 |

## Benchmark

Programa: [`platform/dreamcast`](https://github.com/clatza/retrofish/tree/main/platform/dreamcast).
Corre el `bench` estándar de Stockfish (46 posiciones, profundidad 13) con la configuración
[lite](../port/lite.md) y muestra el resultado en pantalla. Se distribuye como `.cdi` (Flycast,
ODE o CD-R) y como `.elf`/`.bin` (DreamShell).

### Resultados

| Fecha | Versión | Dónde | Tiempo | Nodos | NPS | Firma |
|---|---|---|---|---|---|---|
| 2026-12-07 | v3 | Flycast (emulador) | 159.6 s | 4,596,407 | 28,800 | Distinta (esperada 4,319,411) |
| 2026-12-07 | v4 | Flycast (emulador) | 159.6 s | 4,596,407 | 28,798 | Distinta; difiere desde la posición 1 (185,030 contra 85,102) |
| — | — | Consola real | Pendiente | | | |

![Resultado del bench v3 en Flycast](../../assets/capturas/dc-flycast-bench-resultado-v3.png)

!!! warning "Firma distinta: en investigación"
    El motor completa el bench, pero visita más nodos que en PC. Hasta que la firma coincida, el NPS
    es indicativo y no se usará para estimar Elo.

    **Descartado en PC:** `double` de 32 bits (se compiló en PC cambiando `double` por `float`: misma
    firma), GCC 14 con las opciones de KallistiOS (misma firma), memoria sin inicializar (glibc con
    `perturb`: misma firma) y el borrado de la TT con hilos (v4: mismos nodos en Dreamcast).
    La v5 mostró que la generación de jugadas (perft) y las claves Zobrist son idénticas, pero la
    **evaluación estática** no: el problema está en la evaluación, no en la búsqueda.

    ![Diagnóstico v5 en Flycast](../../assets/capturas/dc-flycast-diag-v5.png)

    La v6 aisló la diferencia: solo cambia el término de **alfiles**, y la diferencia es un múltiplo exacto
    de la penalización «alfil con peones en su mismo color» (`BishopPawns`).

    ![Diagnóstico v6 en Flycast](../../assets/capturas/dc-flycast-diag-v6.png)

    En la v7 la evaluación y la firma coinciden con PC, aunque los objetos del motor son los mismos
    que en la v6.

    ![Diagnóstico v7 en Flycast](../../assets/capturas/dc-flycast-diag-v7.png)
    ![Resultado v7 en Flycast](../../assets/capturas/dc-flycast-bench-resultado-v7.png)

    Al repetir la v6 con la misma configuración de Flycast, también coincide con PC. El motor no
    tenía ningún error: la diferencia de v3 a v6 vino del emulador. Esas pruebas se hicieron con Flycast
    en Windows; la v7 y la repetición, con Flycast en macOS. Lección para la metodología:
    anotar siempre la versión y la configuración del emulador en cada prueba.

    ![Repetición de v6 en Flycast](../../assets/capturas/dc-flycast-diag-v6-repetir.png)

## Problemas encontrados

### 1. Desbordamiento de pila (v1 y v2)

Los hilos de KallistiOS nacen con **32 KB de pila** y el hilo principal tiene 64 KB. La búsqueda de
Stockfish es recursiva: en PC el bench necesita entre 128 y 256 KB. El programa se cerraba al
empezar a buscar ("SH4 exception" en Flycast).

En la v2 se pidió una pila de 2 MB con `pthread_attr_setstacksize()`, pero en KallistiOS v2.1.1 esa
función **no hace nada**, y el error siguió (aserción "Thread stack underrun"):

![Error de pila en Flycast (v2)](../../assets/capturas/dc-flycast-crash-pila.png)

**Solución (v3):** crear los hilos con la función nativa `thd_create_ex()` (2 MB para la búsqueda) y
correr la aplicación en un hilo propio de 256 KB. Opción `RF_KOS_THREADS` en el motor.

## Historial de versiones del benchmark

| Versión | Cambio | Resultado |
|---|---|---|
| v1 | Primera compilación | Se cierra al buscar (pila de 32 KB) |
| v2 | Pila vía pthreads | Igual: la función no hace nada en KOS |
| v3 | Hilos nativos de KOS | Completa el bench; firma distinta |
| v4 | TT borrada en un hilo + diagnóstico por posición | Mismos nodos que v3: la TT no era la causa. 44 de 46 posiciones difieren |
| v5 | Diagnóstico de portabilidad (opciones, perft, evaluación, Zobrist) | Opciones, perft y Zobrist idénticos; **la evaluación estática difiere** (suma 8,018 contra 8,335) |
| v6 | Comparación de la evaluación término a término contra PC | 18 de 44 posiciones difieren; **solo el término de alfiles** (penalización de peones en el color del alfil cuenta de más en alfiles de casillas claras) |
| v7 | Prueba aislada de `pawns_on_same_color_squares` y de la tabla `PopCnt16` | **Firma correcta: 4,319,411**, 0 posiciones distintas, 150.2 s, 28,749 NPS. El motor compilado es idéntico al de v6 (solo cambió `main.cpp`), |
| v6 (repetición) | Misma v6, recompilada, misma configuración que v7 | **Evaluación correcta** (0 de 44 distintas, suma 8,335). Conclusión: el código no tenía error; la diferencia venía de Flycast en **Windows** (v3 a v6); en **macOS** (v7 y repetición) todo coincide. Se confirmará en consola real |
