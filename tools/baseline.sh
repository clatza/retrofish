#!/bin/sh
# Fase 1 de Retrofish: compila Stockfish 11 en PC y en compiladores cruzados (MIPS big-endian, SH-4)
# y verifica que la firma del bench (nodos) coincida en todas las arquitecturas.
# Requiere: git, g++, g++-mips-linux-gnu, g++-sh4-linux-gnu, qemu-user.
set -e
WORK=${1:-/tmp/retrofish-baseline}
mkdir -p "$WORK" && cd "$WORK"
[ -d sf11 ] || git clone --depth 1 --branch sf_11 https://github.com/official-stockfish/Stockfish sf11
cd sf11/src
make -j"$(nproc)" build ARCH=x86-64 COMP=gcc >/dev/null
cp stockfish "$WORK/sf11-x86-64"
for t in mips-linux-gnu sh4-linux-gnu; do
  "$t-g++" -std=c++11 -O3 -DNDEBUG -DNO_PREFETCH -static -pthread *.cpp syzygy/*.cpp -latomic -o "$WORK/sf11-$t"
done
cd "$WORK"
echo "x86-64:";        ./sf11-x86-64 bench 16 1 13 2>&1 | tail -3
echo "MIPS (qemu):";   qemu-mips ./sf11-mips-linux-gnu bench 16 1 13 2>&1 | tail -3
echo "SH-4 (qemu):";   qemu-sh4  ./sf11-sh4-linux-gnu  bench 16 1 13 2>&1 | tail -3
echo "Firma esperada de Stockfish 11: 5156767 nodos"
