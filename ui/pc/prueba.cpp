/*
  Retrofish · banco de pruebas de la interfaz en PC
  Ejecuta un guion de botones y guarda capturas PPM del búfer de 640x480.
  Uso: ./prueba "start a ... shot:nombre wait ..." carpeta
*/
#include "../juego.h"
#include "../motor.h"
#include <cstdio>
#include <sstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

static uint16_t buf[640 * 480];
static Pantalla P{ buf, 640, 480 };

static void guardar(const std::string& f) {
  FILE* o = fopen(f.c_str(), "wb");
  fprintf(o, "P6 640 480 255\n");
  for (int i = 0; i < 640 * 480; ++i) {
      uint16_t c = buf[i];
      unsigned char px[3] = { (unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63) << 2), (unsigned char)((c & 31) << 3) };
      fwrite(px, 1, 3, o);
  }
  fclose(o);
}

static void paso(uint32_t b) {
  Juego::cuadro(b);
  Juego::dibujar(P);
  std::this_thread::sleep_for(std::chrono::milliseconds(2));
}

int main(int argc, char** argv) {
  Motor::iniciar();
  Juego::iniciar("PC");
  paso(0);
  std::istringstream g(argv[1]);
  std::string t, dir = argv[2];
  while (g >> t) {
      uint32_t b = 0;
      if (t == "u") b = B_ARRIBA; else if (t == "d") b = B_ABAJO; else if (t == "l") b = B_IZQ;
      else if (t == "r") b = B_DER; else if (t == "a") b = B_A; else if (t == "b") b = B_B;
      else if (t == "x") b = B_X; else if (t == "y") b = B_Y; else if (t == "start") b = B_START;
      else if (t == "wait") {            // hasta que el motor juegue
          for (int i = 0; i < 20000; ++i) { paso(0); if (!Motor::pensando() && i > 5) break; }
          continue;
      } else if (t.rfind("frames:", 0) == 0) {
          int n = std::stoi(t.substr(7));
          for (int i = 0; i < n; ++i) paso(0);
          continue;
      } else if (t.rfind("shot:", 0) == 0) {
          Juego::dibujar(P); guardar(dir + "/" + t.substr(5) + ".ppm");
          printf("captura %s\n", t.substr(5).c_str());
          continue;
      }
      paso(b); paso(0);
  }
  return 0;
}
