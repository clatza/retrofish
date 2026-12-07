/*
  Retrofish · interfaz común · juego
  Lógica y dibujo de la partida en un búfer RGB565 de 640x480, sin depender de la consola.
  Cada plataforma solo aporta los botones y copia el búfer a la pantalla.
  Licencia: GPLv3.
*/
#pragma once
#include <cstdint>

enum Boton : uint32_t {
  B_ARRIBA = 1, B_ABAJO = 2, B_IZQ = 4, B_DER = 8,
  B_A = 16, B_B = 32, B_X = 64, B_Y = 128, B_START = 256
};

struct Pantalla { uint16_t* px; int ancho, alto; };   // ancho = 640, alto = 480

namespace Juego {
// después de Motor::iniciar(); plataforma = nombre de la consola para la portada ("Dreamcast")
void iniciar(const char* plataforma);
void cuadro(uint32_t pulsados);       // una vez por cuadro (60 Hz), con los botones recién pulsados
bool dibujar(Pantalla& p);            // dibuja si hubo cambios; devuelve true si dibujó
}
