/*
  Retrofish · interfaz común · juego (ver juego.h)
  Licencia: GPLv3.
*/
#include "juego.h"
#include "motor.h"
#include "recursos.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace Juego {

// ---------------------------------------------------------------- colores (RGB565)
static constexpr uint16_t C(uint32_t rgb) {
  return uint16_t(((rgb >> 19) << 11) | (((rgb >> 10) & 63) << 5) | ((rgb >> 3) & 31));
}
static const uint16_t FONDO = C(0x13211a), PANEL = C(0x1d3328), CLARA = C(0xd7e4c8), OSCURA = C(0x5d8f6a),
  TEXTO = C(0xf2efe3), TENUE = C(0x9fb5a5), ACENTO = C(0xc9b98a), ROJO = C(0xc8323c),
  ULT_CLARA = C(0xe8e39a), ULT_OSCURA = C(0xa9b65c), MARCO = C(0x0b130f);
static const uint16_t PB[4] = { 0, C(0xf4f1e6), C(0x13211a), C(0x4a4a40) };   // pieza blanca
static const uint16_t PN[4] = { 0, C(0x2a2d2b), C(0x0c100e), C(0x8d978f) };   // pieza negra

// ---------------------------------------------------------------- disposición
static const int S = 56, BX = 22, BY = 8;          // casilla y esquina del tablero
static const int PX = 486;                          // columna del panel

// ---------------------------------------------------------------- textos (es / en)
enum Txt { T_NIVEL, T_TU_BLANCAS, T_TU_NEGRAS, T_DEMO, T_TU_TURNO, T_PENSANDO, T_NODOS, T_JAQUE,
  T_MATE_B, T_MATE_N, T_AHOGADO, T_T50, T_TREP, T_TMAT, T_AYUDA1, T_AYUDA2, T_AYUDA3,
  T_M_SEGUIR, T_M_BLANCAS, T_M_NEGRAS, T_M_DEMO, T_M_NIVEL, T_M_GIRAR, T_M_IDIOMA, T_M_TITULO,
  T_CORONAR, T_FIN_AYUDA, T_IDIOMA, T_EVAL, T_MATE_C, T_TABLAS_C, T_N };
static const char* TXT[2][T_N] = {
  { "Nivel", "Tú: blancas", "Tú: negras", "Demostración", "Tu turno", "Pensando…", "nodos", "¡Jaque!",
    "Mate: ganan blancas", "Mate: ganan negras", "Tablas: ahogado", "Tablas: 50 jugadas",
    "Tablas: repetición", "Tablas: material", "A mover  B soltar", "X deshacer", "START menú",
    "Continuar", "Jugar con blancas", "Jugar con negras", "Demostración", "Nivel", "Girar tablero",
    "Idioma", "Retrofish", "Coronar", "START: menú", "Español", "Eval", "mate", "tablas" },
  { "Level", "You: white", "You: black", "Demo", "Your move", "Thinking…", "nodes", "Check!",
    "Mate: white wins", "Mate: black wins", "Draw: stalemate", "Draw: 50 moves",
    "Draw: repetition", "Draw: material", "A move  B drop", "X take back", "START menu",
    "Resume", "Play as white", "Play as black", "Demo", "Level", "Flip board",
    "Language", "Retrofish", "Promote", "START: menu", "English", "Eval", "mate", "draw" } };

// ---------------------------------------------------------------- estado
enum Modo { JUEGO, MENU, CORONAR };
static Modo modo = MENU;
static int idioma = 0, nivel = 3, menu_i = 1, coronar_i = 0;
static bool humano_blancas = true, demo = false, girado = false, fin = false, sucio = true, iniciada = false;
static int cursor = 12, sel = -1, cuadros = 0, espera = 0;
static std::vector<Motor::Jugada> destinos, opciones_coronar;
static const char* T(Txt t) { return TXT[idioma][t]; }

// ---------------------------------------------------------------- dibujo básico
static Pantalla* P;
static void rect(int x, int y, int w, int h, uint16_t c) {
  if (x < 0) w += x, x = 0;
  if (y < 0) h += y, y = 0;
  if (x + w > P->ancho) w = P->ancho - x;
  if (y + h > P->alto) h = P->alto - y;
  for (int j = 0; j < h; ++j) {
      uint16_t* f = P->px + (y + j) * P->ancho + x;
      for (int i = 0; i < w; ++i) f[i] = c;
  }
}
static void marco(int x, int y, int w, int h, int g, uint16_t c) {
  rect(x, y, w, g, c); rect(x, y + h - g, w, g, c); rect(x, y, g, h, c); rect(x + w - g, y, g, h, c);
}
static uint16_t mezcla(uint16_t a, uint16_t b, int t) {   // t de 0 (a) a 15 (b)
  int r = ((a >> 11) * (15 - t) + (b >> 11) * t) / 15;
  int g = (((a >> 5) & 63) * (15 - t) + ((b >> 5) & 63) * t) / 15;
  int bl = ((a & 31) * (15 - t) + (b & 31) * t) / 15;
  return uint16_t((r << 11) | (g << 5) | bl);
}

// Texto UTF-8 con la fuente generada (ASCII más letras del español)
static std::vector<uint32_t> extra;
static int indice_glifo(uint32_t cp) {
  if (cp >= 32 && cp < 127) return int(cp - 32);
  for (size_t i = 0; i < extra.size(); ++i) if (extra[i] == cp) return 95 + int(i);
  return '?' - 32;
}
static std::vector<uint32_t> utf8(const char* s) {
  std::vector<uint32_t> v;
  const unsigned char* p = (const unsigned char*)s;
  while (*p) {
      uint32_t c = *p++;
      if (c >= 0xF0) { c = (c & 7) << 18 | (p[0] & 63) << 12 | (p[1] & 63) << 6 | (p[2] & 63); p += 3; }
      else if (c >= 0xE0) { c = (c & 15) << 12 | (p[0] & 63) << 6 | (p[1] & 63); p += 2; }
      else if (c >= 0xC0) { c = (c & 31) << 6 | (p[0] & 63); p += 1; }
      v.push_back(c);
  }
  return v;
}
static int texto(int x, int y, const char* s, uint16_t color, bool grande = false) {
  const int W = grande ? FUENTE_G_W : FUENTE_W, H = grande ? FUENTE_G_H : FUENTE_H;
  const uint8_t* D = grande ? FUENTE_G_DATA : FUENTE_DATA;
  for (uint32_t cp : utf8(s)) {
      size_t base = size_t(indice_glifo(cp)) * W * H;
      for (int j = 0; j < H; ++j)
          for (int i = 0; i < W; ++i) {
              size_t k = base + j * W + i;
              int a = (k & 1) ? (D[k >> 1] & 15) : (D[k >> 1] >> 4);
              int px = x + i, py = y + j;
              if (a && px >= 0 && px < P->ancho && py >= 0 && py < P->alto) {
                  uint16_t& d = P->px[py * P->ancho + px];
                  d = a == 15 ? color : mezcla(d, color, a);
              }
          }
      x += W;
  }
  return x;
}
static int ancho_texto(const char* s, bool grande = false) {
  return int(utf8(s).size()) * (grande ? FUENTE_G_W : FUENTE_W);
}

static void dibujar_pieza(int x, int y, int p, int escala = 2) {
  if (!p) return;
  const uint16_t* pal = (p < 8) ? PB : PN;
  const uint8_t* m = PIEZAS[(p & 7) - 1];
  for (int j = 0; j < PIEZA_B; ++j)
      for (int i = 0; i < PIEZA_B; ++i)
          if (int v = m[j * PIEZA_B + i])
              rect(x + i * escala, y + j * escala, escala, escala, pal[v]);
}

static void dibujar_pez(int x, int y, int escala) {
  for (int j = 0; j < 16; ++j)
      for (int i = 0; i < 16; ++i)
          if (PEZ[j * 16 + i] != 1) rect(x + i * escala, y + j * escala, escala, escala, PEZ[j * 16 + i]);
}

// ---------------------------------------------------------------- tablero
static void casilla_xy(int s, int& x, int& y) {
  int f = s & 7, r = s >> 3;
  if (girado) f = 7 - f, r = 7 - r;
  x = BX + f * S; y = BY + (7 - r) * S;
}

static void dibujar_tablero() {
  int ud = -1, uh = -1;
  Motor::ultima(ud, uh);
  int rey_jaque = Motor::en_jaque() ? Motor::casilla_rey(Motor::turno_blancas()) : -1;
  for (int s = 0; s < 64; ++s) {
      int x, y; casilla_xy(s, x, y);
      bool clara = ((s & 7) + (s >> 3)) & 1;
      uint16_t c = clara ? CLARA : OSCURA;
      if (s == ud || s == uh) c = clara ? ULT_CLARA : ULT_OSCURA;
      if (s == sel) c = ACENTO;
      rect(x, y, S, S, c);
      if (s == rey_jaque) { marco(x, y, S, S, 4, ROJO); rect(x + 4, y + 4, S - 8, S - 8, mezcla(c, ROJO, 6)); }
      dibujar_pieza(x + 2, y + 2, Motor::pieza(s));
  }
  for (const auto& j : destinos) {          // casillas a las que puede ir la pieza elegida
      int x, y; casilla_xy(j.hasta, x, y);
      if (Motor::pieza(j.hasta)) marco(x + 2, y + 2, S - 4, S - 4, 3, MARCO);
      else rect(x + S / 2 - 6, y + S / 2 - 6, 12, 12, MARCO);
  }
  if (modo == JUEGO && !fin) {
      int x, y; casilla_xy(cursor, x, y);
      marco(x, y, S, S, 4, MARCO);
      marco(x + 1, y + 1, S - 2, S - 2, 2, TEXTO);
  }
  marco(BX - 2, BY - 2, 8 * S + 4, 8 * S + 4, 2, MARCO);
  char b[2] = { 0, 0 };
  for (int i = 0; i < 8; ++i) {             // coordenadas
      b[0] = char('1' + (girado ? 7 - i : i));
      texto(BX - 16, BY + (7 - i) * S + S / 2 - FUENTE_H / 2, b, TENUE);
      b[0] = char('a' + (girado ? 7 - i : i));
      texto(BX + i * S + S / 2 - FUENTE_W / 2, BY + 8 * S + 1, b, TENUE);
  }
}

static const char* texto_estado(Motor::Estado e) {
  switch (e) {
  case Motor::MATE: return Motor::turno_blancas() ? T(T_MATE_N) : T(T_MATE_B);
  case Motor::AHOGADO: return T(T_AHOGADO);
  case Motor::TABLAS_50: return T(T_T50);
  case Motor::TABLAS_REPETICION: return T(T_TREP);
  case Motor::TABLAS_MATERIAL: return T(T_TMAT);
  default: return "";
  }
}

static bool turno_motor() { return demo || Motor::turno_blancas() != humano_blancas; }

static void dibujar_panel() {
  rect(PX - 6, 0, P->ancho - PX + 6, P->alto, PANEL);
  dibujar_pez(PX, 6, 2);
  texto(PX + 38, 10, T(T_M_TITULO), TEXTO, true);
  char b[64];
  snprintf(b, sizeof b, "%s %d/8", T(T_NIVEL), nivel);
  texto(PX, 48, b, ACENTO);
  texto(PX, 68, demo ? T(T_DEMO) : (humano_blancas ? T(T_TU_BLANCAS) : T(T_TU_NEGRAS)), TENUE);

  Motor::Estado e = Motor::estado();
  int y = 98;
  if (e != Motor::JUEGA) {               // resultado corto; el texto largo va en el recuadro
      if (e == Motor::MATE) snprintf(b, sizeof b, "%s (%s)", Motor::turno_blancas() ? "0-1" : "1-0", T(T_MATE_C));
      else snprintf(b, sizeof b, "1/2 (%s)", T(T_TABLAS_C));
      texto(PX, y, b, ACENTO);
  }
  else if (Motor::pensando()) texto(PX, y, T(T_PENSANDO), TEXTO);
  else if (!turno_motor()) texto(PX, y, T(T_TU_TURNO), TEXTO);
  if (e == Motor::JUEGA && Motor::en_jaque()) texto(PX, y + 20, T(T_JAQUE), ROJO);
  else if (Motor::pensando()) {
      snprintf(b, sizeof b, "%llu %s", Motor::nodos(), T(T_NODOS));
      texto(PX, y + 20, b, TENUE);
  }
  if (Motor::jugadas()) {
      int v = Motor::evaluacion();
      if (v > 9000 || v < -9000) snprintf(b, sizeof b, "%s %c#", T(T_EVAL), v < 0 ? '-' : '+'); else
      snprintf(b, sizeof b, "%s %c%d.%02d", T(T_EVAL), v < 0 ? '-' : '+', (v < 0 ? -v : v) / 100, (v < 0 ? -v : v) % 100);
      texto(PX, y + 40, b, TENUE);
  }

  // Lista de jugadas: las últimas que caben
  const auto& n = Motor::notacion();
  const int y0 = 170, lineas = 12;
  int total = int(n.size() + 1) / 2, primera = total > lineas ? total - lineas : 0;
  for (int l = primera; l < total; ++l) {
      snprintf(b, sizeof b, "%d.", l + 1);
      int yy = y0 + (l - primera) * 19;
      texto(PX, yy, b, TENUE);
      texto(PX + 36, yy, n[2 * l].c_str(), TEXTO);
      if (2 * l + 1 < int(n.size())) texto(PX + 96, yy, n[2 * l + 1].c_str(), TEXTO);
  }
  texto(PX, 412, T(T_AYUDA1), TENUE);
  texto(PX, 432, T(T_AYUDA2), TENUE);
  texto(PX, 452, T(T_AYUDA3), TENUE);
}

static void caja(int x, int y, int w, int h) {
  rect(x, y, w, h, PANEL);
  marco(x, y, w, h, 2, ACENTO);
  marco(x - 2, y - 2, w + 4, h + 4, 2, MARCO);
}

static const int MENU_N = 7;
static void dibujar_menu() {
  const int w = 300, h = 60 + MENU_N * 30, x = BX + 4 * S - w / 2, y = BY + 4 * S - h / 2;
  caja(x, y, w, h);
  dibujar_pez(x + 16, y + 12, 2);
  texto(x + 54, y + 16, T(T_M_TITULO), TEXTO, true);
  char b[64];
  for (int i = 0; i < MENU_N; ++i) {
      int yy = y + 56 + i * 30;
      const char* s = "";
      switch (i) {
      case 0: s = T(T_M_SEGUIR); break;
      case 1: s = T(T_M_BLANCAS); break;
      case 2: s = T(T_M_NEGRAS); break;
      case 3: s = T(T_M_DEMO); break;
      case 4: snprintf(b, sizeof b, "%s  < %d >", T(T_M_NIVEL), nivel); s = b; break;
      case 5: s = T(T_M_GIRAR); break;
      case 6: snprintf(b, sizeof b, "%s  < %s >", T(T_M_IDIOMA), T(T_IDIOMA)); s = b; break;
      }
      bool gris = (i == 0 && (fin || !iniciada));
      if (i == menu_i) rect(x + 10, yy - 4, w - 20, 26, OSCURA);
      texto(x + 24, yy, s, gris ? TENUE : (i == menu_i ? TEXTO : TENUE));
  }
}

static void dibujar_coronar() {
  const int w = 4 * 60 + 20, h = 100, x = BX + 4 * S - w / 2, y = BY + 4 * S - h / 2;
  caja(x, y, w, h);
  texto(x + 12, y + 8, T(T_CORONAR), TEXTO);
  for (int i = 0; i < 4; ++i) {
      int xx = x + 10 + i * 60, yy = y + 34;
      if (i == coronar_i) rect(xx, yy, 58, 58, ACENTO);
      dibujar_pieza(xx + 3, yy + 3, (Motor::turno_blancas() ? 0 : 8) + 5 - i);
  }
}

static void dibujar_fin() {
  const char* s = texto_estado(Motor::estado());
  int w = ancho_texto(s, true) + 40; if (w < 240) w = 240;
  const int h = 80, x = BX + 4 * S - w / 2, y = BY + 4 * S - h / 2;
  caja(x, y, w, h);
  texto(x + (w - ancho_texto(s, true)) / 2, y + 14, s, TEXTO, true);
  texto(x + (w - ancho_texto(T(T_FIN_AYUDA))) / 2, y + 48, T(T_FIN_AYUDA), TENUE);
}

bool dibujar(Pantalla& p) {
  if (!sucio) return false;
  sucio = false;
  P = &p;
  rect(0, 0, p.ancho, p.alto, FONDO);
  dibujar_tablero();
  dibujar_panel();
  if (modo == MENU) dibujar_menu();
  else if (modo == CORONAR) dibujar_coronar();
  else if (fin) dibujar_fin();
  return true;
}

// ---------------------------------------------------------------- lógica
void iniciar() {
  extra = utf8(FUENTE_EXTRA);
  modo = MENU; menu_i = 1; sucio = true;
}

static void nueva(bool blancas, bool es_demo) {
  Motor::nueva_partida();
  humano_blancas = blancas; demo = es_demo; girado = !blancas && !es_demo;
  fin = false; sel = -1; destinos.clear();
  cursor = blancas ? 12 : 52;            // e2 / e7
  modo = JUEGO; espera = es_demo ? 30 : 0; iniciada = true;
}

static void tras_jugada() {
  sel = -1; destinos.clear();
  fin = Motor::estado() != Motor::JUEGA;
}

static void mover_cursor(int df, int dr) {
  if (girado) df = -df, dr = -dr;
  int f = (cursor & 7) + df, r = (cursor >> 3) + dr;
  if (f >= 0 && f < 8 && r >= 0 && r < 8) cursor = r * 8 + f;
}

static void pulsar_a() {
  if (fin || turno_motor()) return;
  for (const auto& j : destinos)
      if (j.hasta == cursor) {
          if (j.promocion) {                     // varias jugadas con el mismo destino: elegir pieza
              opciones_coronar.clear();
              for (const auto& k : destinos) if (k.hasta == cursor) opciones_coronar.push_back(k);
              coronar_i = 0; modo = CORONAR;
              return;
          }
          Motor::jugar(j);
          tras_jugada();
          return;
      }
  int p = Motor::pieza(cursor);
  if (p && ((p < 8) == Motor::turno_blancas())) {
      sel = cursor;
      destinos = Motor::legales_desde(cursor);
  } else { sel = -1; destinos.clear(); }
}

void cuadro(uint32_t b) {
  ++cuadros;
  if (b) sucio = true;

  if (modo == MENU) {
      if (b & B_ARRIBA) menu_i = (menu_i + MENU_N - 1) % MENU_N;
      if (b & B_ABAJO) menu_i = (menu_i + 1) % MENU_N;
      if (menu_i == 4 && (b & (B_IZQ | B_DER))) nivel = (b & B_IZQ) ? (nivel > 1 ? nivel - 1 : 1) : (nivel < 8 ? nivel + 1 : 8);
      if (menu_i == 6 && (b & (B_IZQ | B_DER | B_A))) idioma ^= 1;
      if (b & B_A) {
          switch (menu_i) {
          case 0: if (iniciada && !fin) modo = JUEGO; break;
          case 1: nueva(true, false); break;
          case 2: nueva(false, false); break;
          case 3: nueva(true, true); break;
          case 5: girado = !girado; break;
          }
      }
      if ((b & (B_B | B_START)) && iniciada && !fin) modo = JUEGO;
      return;
  }

  if (modo == CORONAR) {
      int n = int(opciones_coronar.size());
      if (b & B_IZQ) coronar_i = (coronar_i + n - 1) % n;
      if (b & B_DER) coronar_i = (coronar_i + 1) % n;
      if (b & B_B) modo = JUEGO;
      if (b & B_A) {
          int quiero = 5 - coronar_i;        // dama, torre, alfil, caballo
          for (const auto& j : opciones_coronar)
              if (j.promocion == quiero) { Motor::jugar(j); tras_jugada(); break; }
          modo = JUEGO;
      }
      return;
  }

  // modo JUEGO
  if (b & B_START) { Motor::detener(); modo = MENU; menu_i = fin ? 1 : 0; sucio = true; return; }
  if (b & B_ARRIBA) mover_cursor(0, 1);
  if (b & B_ABAJO) mover_cursor(0, -1);
  if (b & B_IZQ) mover_cursor(-1, 0);
  if (b & B_DER) mover_cursor(1, 0);
  if (b & B_B) { sel = -1; destinos.clear(); }
  if (b & B_A) pulsar_a();
  if ((b & B_X) && !demo) {                   // deshacer hasta el turno del jugador
      Motor::deshacer(Motor::turno_blancas() == humano_blancas ? 2 : 1);
      if (Motor::turno_blancas() != humano_blancas) Motor::deshacer(1);
      fin = false; sel = -1; destinos.clear();
  }
  if (b & B_Y) girado = !girado;

  // turno del motor
  if (!fin && turno_motor()) {
      if (espera > 0) { --espera; return; }
      if (!Motor::pensando()) { Motor::pensar(nivel); sucio = true; }
      else if (Motor::listo()) {
          Motor::jugar(Motor::mejor());
          tras_jugada();
          if (demo) espera = 40;
          sucio = true;
      } else if (cuadros % 30 == 0) sucio = true;   // refresca el contador de nodos
  }
}

}
