/*
  Retrofish: parámetros de memoria de Stockfish 11 configurables en tiempo de compilación.
  Sin definir nada, el motor es idéntico a Stockfish 11 (misma firma de bench: 5156767).
*/
#ifndef RETROFISH_H_INCLUDED
#define RETROFISH_H_INCLUDED

// Entradas de la tabla hash de peones (original: 131072, 88 bytes cada una)
#ifndef RF_PAWN_ENTRIES
#define RF_PAWN_ENTRIES 131072
#endif

// Entradas de la tabla hash de material (original: 8192, 40 bytes cada una)
#ifndef RF_MATERIAL_ENTRIES
#define RF_MATERIAL_ENTRIES 8192
#endif

// Historial de continuación: el original usa 4 tablas de 2 MB ([enJaque][captura]).
// Con RF_SINGLE_CONTHIST se usa una sola tabla de 2 MB para todos los casos.
#ifdef RF_SINGLE_CONTHIST
#define RF_CH_DIM [1][1]
#define RF_CH_IDX(a, b) [0][0]
#else
#define RF_CH_DIM [2][2]
#define RF_CH_IDX(a, b) [a][b]
#endif

// Tamaño fijo de la tabla de transposición en KB (si se define, ignora la opción Hash)
// #define RF_TT_KB 512

#include <cstdint>

// Resultados del último bench (los usa la interfaz de cada consola)
extern uint64_t RF_bench_nodes;
extern int64_t RF_bench_ms;
#define RF_BENCH_MAX_POS 64
extern uint64_t RF_bench_pos_nodes[RF_BENCH_MAX_POS];  // nodos por posición
extern int RF_bench_pos_count;
#ifdef __cplusplus
#include <string>
#include <vector>
extern std::vector<std::string> RF_diag_fens;  // posiciones del diagnóstico (sin jaque)
extern std::vector<int> RF_diag_evals;         // evaluación estática de cada una
#endif

// Resultado de la última búsqueda, para la interfaz gráfica (search.cpp)
extern volatile bool RF_ui_done;
extern volatile int RF_ui_bestmove;
extern volatile int RF_ui_score;

#endif
