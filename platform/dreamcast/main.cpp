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

  for (;;) {
    printf("Bench: 47 posiciones a profundidad 13.\n");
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
