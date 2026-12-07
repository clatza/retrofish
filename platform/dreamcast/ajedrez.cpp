/*
  Retrofish · Dreamcast · juego de ajedrez
  Usa la interfaz común (ui/juego.cpp) y Stockfish 11 lite (ui/motor.cpp).
  La plataforma solo lee el control y copia el búfer de 640x480 a la pantalla.
  Licencia: GPLv3 (deriva de Stockfish).
*/
#include <kos.h>
#include <dc/sq.h>
#include "juego.h"
#include "motor.h"

KOS_INIT_FLAGS(INIT_DEFAULT);

static uint16_t bufer[640 * 480] __attribute__((aligned(32)));

static uint32_t leer_control() {
  maple_device_t* c = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
  if (!c) return 0;
  cont_state_t* st = (cont_state_t*)maple_dev_status(c);
  if (!st) return 0;
  uint32_t k = st->buttons, b = 0;
  if (k & CONT_DPAD_UP) b |= B_ARRIBA;
  if (k & CONT_DPAD_DOWN) b |= B_ABAJO;
  if (k & CONT_DPAD_LEFT) b |= B_IZQ;
  if (k & CONT_DPAD_RIGHT) b |= B_DER;
  if (k & CONT_A) b |= B_A;
  if (k & CONT_B) b |= B_B;
  if (k & CONT_X) b |= B_X;
  if (k & CONT_Y) b |= B_Y;
  if (k & CONT_START) b |= B_START;
  // palanca analógica como cruceta
  if (st->joyy < -64) b |= B_ARRIBA;
  if (st->joyy > 64) b |= B_ABAJO;
  if (st->joyx < -64) b |= B_IZQ;
  if (st->joyx > 64) b |= B_DER;
  return b;
}

static void* app(void*) {
  Pantalla p{ bufer, 640, 480 };
  Motor::iniciar();
  Juego::iniciar("Dreamcast");
  const uint32_t CRUCETA = B_ARRIBA | B_ABAJO | B_IZQ | B_DER;
  uint32_t antes = 0;
  int repetir = 0;
  for (;;) {
      uint32_t ahora = leer_control();
      uint32_t pulsados = ahora & ~antes;
      // repetición automática al mantener la cruceta
      if ((ahora & CRUCETA) && (ahora & CRUCETA) == (antes & CRUCETA)) {
          if (++repetir > 20 && repetir % 6 == 0) pulsados |= ahora & CRUCETA;
      } else repetir = 0;
      antes = ahora;
      Juego::cuadro(pulsados);
      if (Juego::dibujar(p))
          sq_cpy(vram_s, bufer, sizeof bufer);
      thd_sleep(16);     // cede la CPU al hilo de búsqueda
  }
  return NULL;
}

int main(int, char**) {
  vid_set_mode(DM_640x480, PM_RGB565);
  // La pila por defecto de KOS (32 KB) no alcanza para Stockfish: hilo propio de 256 KB
  kthread_attr_t attr = {};
  attr.stack_size = 256 * 1024;
  attr.prio = PRIO_DEFAULT;
  attr.label = "retrofish";
  kthread_t* t = thd_create_ex(&attr, app, NULL);
  thd_join(t, NULL);
  return 0;
}
