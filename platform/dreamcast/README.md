# Retrofish · Dreamcast

Benchmark de Stockfish 11 lite para Dreamcast (KallistiOS).

```sh
tools/dc-toolchain.sh                      # una sola vez
. ~/kos/environ.sh && make -C platform/dreamcast
mkdcdisc -N -e platform/dreamcast/retrofish-bench.elf -n "RETROFISH BENCH" -o retrofish-bench.cdi
```

- `retrofish-bench.cdi`: Flycast u ODE / CD-R.
- `retrofish-bench.elf` o `.bin`: consola real con DreamShell (desde la tarjeta SD).

Firma esperada del bench (configuración lite): **4,319,411 nodos**.
