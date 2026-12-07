/*
  Retrofish · Dreamcast · benchmark de Stockfish 11 lite
  Corre el bench estándar de Stockfish (profundidad 13, 47 posiciones) y muestra
  el resultado en pantalla. Funciona igual en emulador (Flycast) y en consola real.
  Licencia: GPLv3 (deriva de Stockfish).
*/
#include <kos.h>
#include <cstdio>
#include <iostream>
#include <streambuf>

#include "bitboard.h"
#include "endgame.h"
#include "position.h"
#include "search.h"
#include "thread.h"
#include "tt.h"
#include "uci.h"
#include "retrofish.h"

namespace PSQT { void init(); }

KOS_INIT_FLAGS(INIT_DEFAULT);

// Firma esperada del bench con la configuración lite (medida en PC y en SH-4 con qemu)
static const uint64_t FIRMA_LITE = 4319411;
// Nodos por posición en PC con la misma configuración (diagnóstico)
static const uint64_t NODOS_PC[] = { 85102,178515,146164,95815,29640,63991,110226,274504,89063,39584,108732,131080,104654,174809,45276,43290,68253,29499,203711,238518,76432,25498,75222,86120,17593,46286,149672,77544,70061,59312,79090,100490,243045,155129,65478,31306,37202,78165,187176,57925,229440,5887,7440,0,0,97472 };
static const int N_PC = sizeof(NODOS_PC) / sizeof(NODOS_PC[0]);

class NullBuf : public std::streambuf {
protected:
  int overflow(int c) override { return c; }
};

static void esperar_start() {
  printf("\nPulsa START para reiniciar el bench.\n");
  for (;;) {
    maple_device_t* cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    if (cont) {
      cont_state_t* st = (cont_state_t*)maple_dev_status(cont);
      if (st && (st->buttons & CONT_START)) return;
    }
    thd_sleep(50);
  }
}

static void* app(void*) {

  printf("RETROFISH - Stockfish 11 lite en Dreamcast\n");
  printf("SH-4 200 MHz, 16 MB RAM. TT %d KB, 1 hilo.\n", RF_TT_KB);
  printf("Inicializando tablas...\n");

  UCI::init(Options);
  PSQT::init();
  Bitboards::init();
  Position::init();
  Bitbases::init();
  Endgames::init();
  printf("Tablas listas. Creando hilo de busqueda (pila %d KB)...\n", RF_THREAD_STACK_KB);
  Threads.set(1);
  Search::clear();
  printf("Motor listo.\n");

  {
    printf("\nDiagnostico (comparar con PC):\n");
    char d0[] = "retrofish", d1[] = "rfdiag";
    char* dargv[] = { d0, d1 };
    UCI::loop(2, dargv);
    printf("PC: Contempt=24 Hash=16 Threads=1 Threads.size=1\n");
    printf("PC: eval n=44 suma=8335, zobrist 6b46d27a270bea5a\n");
    printf("Pulsa START para seguir con el bench.\n");
    esperar_start();
  }

  for (;;) {
    printf("Bench: 46 posiciones a profundidad 13.\n");
    printf("Puede tardar varios minutos.\n");

    NullBuf nb;
    std::streambuf* old = std::cout.rdbuf(&nb);  // oculta las líneas "info" de la búsqueda
    char a0[] = "retrofish", a1[] = "bench", a2[] = "1", a3[] = "1", a4[] = "13";
    char* argv[] = { a0, a1, a2, a3, a4 };
    UCI::loop(5, argv);
    std::cout.rdbuf(old);

    uint64_t nps = RF_bench_ms > 0 ? 1000 * RF_bench_nodes / RF_bench_ms : 0;
    printf("\n================ RESULTADO ================\n");
    printf("Tiempo total : %lld ms\n", (long long)RF_bench_ms);
    printf("Nodos        : %llu\n", (unsigned long long)RF_bench_nodes);
    printf("Nodos/seg    : %llu\n", (unsigned long long)nps);
    printf("Firma        : %s (esperada %llu)\n",
           RF_bench_nodes == FIRMA_LITE ? "OK" : "DISTINTA",
           (unsigned long long)FIRMA_LITE);
    int distintas = 0, primera = -1;
    for (int i = 0; i < RF_bench_pos_count && i < N_PC; ++i)
      if (RF_bench_pos_nodes[i] != NODOS_PC[i]) { if (primera < 0) primera = i; ++distintas; }
    printf("Posiciones   : %d (PC: %d), distintas: %d\n", RF_bench_pos_count, N_PC, distintas);
    if (primera >= 0)
      printf("1a distinta  : #%d  DC %llu / PC %llu\n", primera + 1,
             (unsigned long long)RF_bench_pos_nodes[primera], (unsigned long long)NODOS_PC[primera]);
    printf("===========================================\n");
    esperar_start();
  }
  return NULL;
}

int main(int, char**) {
  dbgio_dev_select("fb");
  // El hilo principal de KallistiOS tiene solo 64 KB de pila: la app corre en un hilo propio.
  kthread_attr_t attr = {};
  attr.stack_size = 256 * 1024;
  attr.prio = PRIO_DEFAULT;
  attr.label = "retrofish";
  kthread_t* t = thd_create_ex(&attr, app, NULL);
  if (!t) { printf("No se pudo crear el hilo principal.\n"); for (;;) thd_sleep(1000); }
  thd_join(t, NULL);
  return 0;
}
