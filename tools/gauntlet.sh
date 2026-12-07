#!/bin/sh
# Fase 2 de Retrofish: mide el costo en Elo de cada variante "lite" contra Stockfish 11 original.
# Partidas a nodos fijos (20,000 por jugada), Hash=1, un hilo, libro 8moves_v3 (official-stockfish/books).
# Uso: tools/gauntlet.sh <dir_binarios> <libro.pgn> <fastchess>
BIN=${1:-/tmp}; BOOK=${2:-8moves_v3.pgn}; FC=${3:-fastchess}
for v in lite ch1 tt256; do
  "$FC" -engine cmd="$BIN/rf-$v" name=$v -engine cmd="$BIN/rf-orig" name=orig \
    -each proto=uci nodes=20000 tc=inf option.Hash=1 option.Threads=1 \
    -openings file="$BOOK" format=pgn order=random -rounds 400 -games 2 -repeat -concurrency 4 -recover \
    > "resultado-$v.log" 2>&1
done
# Variantes (flags de compilación, ver engine/sf11/retrofish.h):
#   orig : sin flags
#   lite : -DRF_PAWN_ENTRIES=1024 -DRF_MATERIAL_ENTRIES=512 -DRF_SINGLE_CONTHIST -DRF_TT_KB=512
#   ch1  : -DRF_SINGLE_CONTHIST
#   tt256: -DRF_TT_KB=256
