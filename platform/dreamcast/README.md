# Retrofish · Dreamcast

Stockfish 11 lite para Dreamcast (KallistiOS): el juego de ajedrez y el benchmark.

```sh
tools/dc-toolchain.sh                      # una sola vez
. ~/kos/environ.sh && make -C platform/dreamcast
mkdcdisc -N -e platform/dreamcast/retrofish-ajedrez.elf -n "RETROFISH" -o retrofish-ajedrez.cdi
mkdcdisc -N -e platform/dreamcast/retrofish-bench.elf -n "RETROFISH BENCH" -o retrofish-bench.cdi
```

- `retrofish-ajedrez`: juego con interfaz gráfica (código común en `ui/`, capa de consola en `ajedrez.cpp`).
- `retrofish-bench`: benchmark; firma esperada (configuración lite): **4,319,411 nodos**.
- `.cdi`: Flycast u ODE / CD-R. `.elf` o `.bin`: consola real con DreamShell (desde la tarjeta SD).

La interfaz se puede probar en PC sin consola: `ui/pc/prueba.cpp` ejecuta un guion de botones y
guarda capturas del búfer.
