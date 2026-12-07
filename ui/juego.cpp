/*
  Retrofish · interfaz común · juego (ver juego.h)
  Plantilla base para todas las consolas: portada, menú, opciones, créditos y partida.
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

static const char* VERSION = "v3";

// ---------------------------------------------------------------- colores y temas (RGB565)
static uint16_t C(uint32_t rgb) {
  return uint16_t(((rgb >> 19) << 11) | (((rgb >> 10) & 63) << 5) | ((rgb >> 3) & 31));
}
struct Tema { const char* nombre[2]; uint32_t fondo, panel, clara, oscura, ult_clara, ult_oscura, acento, texto, tenue; };
static const Tema TEMAS[] = {
  { { "Retrofish", "Retrofish" }, 0x13211a, 0x1d3328, 0xd7e4c8, 0x5d8f6a, 0xe8e39a, 0xa9b65c, 0xc9b98a, 0xf2efe3, 0x9fb5a5 },
  { { "Madera", "Wood" },          0x24170f, 0x36251a, 0xf0d9b5, 0xb58863, 0xf6eb8f, 0xd9b24f, 0xe6b85c, 0xf6eee2, 0xc2ab90 },
  { { "Océano", "Ocean" },         0x0f1a2a, 0x1a2a40, 0xdee6ef, 0x6f8fb3, 0xf0e9a0, 0x9fb27a, 0xe0c070, 0xeef2f7, 0x93a6bf },
  { { "Grises", "Grey" },          0x161616, 0x262626, 0xd4d4d4, 0x8a8a8a, 0xe9e2a6, 0xb5ac6c, 0xf0f0f0, 0xf4f4f4, 0xa8a8a8 },
  { { "Consola", "Console" },      0x1b1b26, 0x2a2a3b, 0xf1efe9, 0xe07a2e, 0xf3e38c, 0xd9a43a, 0xe07a2e, 0xf4f2ee, 0xaaa8bc },
};
static const int N_TEMAS = sizeof(TEMAS) / sizeof(TEMAS[0]);
static uint16_t FONDO, PANEL, CLARA, OSCURA, ULT_CLARA, ULT_OSCURA, ACENTO, TEXTO, TENUE;
static uint16_t ROJO, MARCO, PB[4], PN[4];
static void aplicar_tema(int t) {
  const Tema& m = TEMAS[t];
  FONDO = C(m.fondo); PANEL = C(m.panel); CLARA = C(m.clara); OSCURA = C(m.oscura);
  ULT_CLARA = C(m.ult_clara); ULT_OSCURA = C(m.ult_oscura); ACENTO = C(m.acento);
  TEXTO = C(m.texto); TENUE = C(m.tenue);
  ROJO = C(0xc8323c); MARCO = C(0x0b130f);
  PB[1] = C(0xf4f1e6); PB[2] = C(0x13211a); PB[3] = C(0x4a4a40);    // pieza blanca: relleno, contorno, detalle
  PN[1] = C(0x2a2d2b); PN[2] = C(0x0c100e); PN[3] = C(0x8d978f);    // pieza negra
}

// ---------------------------------------------------------------- disposición
static const int S = 56, BX = 22, BY = 8;          // casilla y esquina del tablero
static const int PX = 486;                          // columna del panel

// ---------------------------------------------------------------- textos (es / en)
enum Txt { T_ELO, T_MAX, T_TU_BLANCAS, T_TU_NEGRAS, T_DEMO, T_TU_TURNO, T_PENSANDO, T_NODOS, T_JAQUE,
  T_MATE_B, T_MATE_N, T_AHOGADO, T_T50, T_TREP, T_TMAT, T_AYUDA1, T_AYUDA2, T_AYUDA3,
  T_M_SEGUIR, T_M_BLANCAS, T_M_NEGRAS, T_M_DEMO, T_M_OPCIONES, T_M_CREDITOS,
  T_O_TEMA, T_O_JUGADAS, T_O_COORD, T_O_EVAL, T_O_CORONAR, T_O_IDIOMA, T_O_GIRAR, T_O_VOLVER,
  T_SI, T_NO, T_ELEGIR, T_DAMA, T_IDIOMA, T_CORONAR, T_FIN_AYUDA, T_EVAL, T_MATE_C, T_TABLAS_C,
  T_PORTADA, T_PULSA, T_POR, T_MOTOR, T_LIC, T_FUENTES, T_VOLVER_B, T_ELO_NOTA,
  T_M_BENCH, T_B_POS, T_B_NODOS, T_B_TIEMPO, T_B_NPS, T_B_FIRMA, T_B_OK, T_B_MAL, T_B_FOTO, T_B_CANCELAR, T_B_NOTA, T_N };
static const char* TXT[2][T_N] = {
  { "Elo", "máx.", "Tú: blancas", "Tú: negras", "Demostración", "Tu turno", "Pensando…", "nodos", "¡Jaque!",
    "Mate: ganan blancas", "Mate: ganan negras", "Tablas: ahogado", "Tablas: 50 jugadas",
    "Tablas: repetición", "Tablas: material", "A mover  B soltar", "X deshacer", "START menú",
    "Continuar", "Jugar con blancas", "Jugar con negras", "Demostración", "Opciones", "Créditos",
    "Tema", "Ver jugadas", "Coordenadas", "Evaluación", "Coronar", "Idioma", "Girar tablero", "Volver",
    "sí", "no", "elegir", "dama", "Español", "Coronar", "START: menú", "Eval", "mate", "tablas",
    "Stockfish 11 para", "Pulsa START", "por", "Motor: Stockfish 11 (GPLv3)",
    "Licencia: GPLv3", "Fuente y piezas: DejaVu", "B: volver", "Elo nominal de Stockfish",
    "Rendimiento", "Posición", "Nodos", "Tiempo", "Nodos/s", "Firma", "correcta", "distinta, esperada",
    "Toma una foto y compártela", "B: cancelar", "46 posiciones a profundidad 13" },
  { "Elo", "max", "You: white", "You: black", "Demo", "Your move", "Thinking…", "nodes", "Check!",
    "Mate: white wins", "Mate: black wins", "Draw: stalemate", "Draw: 50 moves",
    "Draw: repetition", "Draw: material", "A move  B drop", "X take back", "START menu",
    "Resume", "Play as white", "Play as black", "Demo", "Options", "Credits",
    "Theme", "Show moves", "Coordinates", "Evaluation", "Promotion", "Language", "Flip board", "Back",
    "on", "off", "choose", "queen", "English", "Promote", "START: menu", "Eval", "mate", "draw",
    "Stockfish 11 for", "Press START", "by", "Engine: Stockfish 11 (GPLv3)",
    "Licence: GPLv3", "Font and pieces: DejaVu", "B: back", "Stockfish nominal Elo",
    "Benchmark", "Position", "Nodes", "Time", "Nodes/s", "Signature", "correct", "differs, expected",
    "Take a photo and share it", "B: cancel", "46 positions at depth 13" } };

// ---------------------------------------------------------------- ajustes (configurables por el jugador)
struct Ajustes {
  int idioma = 0, tema = 0, elo = 1700;           // elo 0 = sin límite
  bool ver_jugadas = true, coordenadas = true, evaluacion = true, auto_dama = false;
};
static Ajustes aj;

// ---------------------------------------------------------------- estado
enum Modo { PORTADA, JUEGO, MENU, OPCIONES, CREDITOS, CORONAR, BENCH };
static Modo modo = PORTADA;
static const char* plataforma = "";
static int menu_i = 1, opc_i = 0, coronar_i = 0, bench_pos_vista = -1;
static bool humano_blancas = true, demo = false, girado = false, fin = false, sucio = true, iniciada = false;
static int cursor = 12, sel = -1, cuadros = 0, espera = 0;
static std::vector<Motor::Jugada> destinos, opciones_coronar;
static const char* T(Txt t) { return TXT[aj.idioma][t]; }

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
static void centrado(int y, const char* s, uint16_t c, bool grande = false) {
  texto((P->ancho - ancho_texto(s, grande)) / 2, y, s, c, grande);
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

static void texto_elo(char* b, size_t n) {
  if (aj.elo) snprintf(b, n, "%s %d", T(T_ELO), aj.elo);
  else snprintf(b, n, "%s %s", T(T_ELO), T(T_MAX));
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
  if (aj.ver_jugadas)
      for (const auto& j : destinos) {      // casillas a las que puede ir la pieza elegida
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
  if (aj.coordenadas) {
      char b[2] = { 0, 0 };
      for (int i = 0; i < 8; ++i) {
          b[0] = char('1' + (girado ? 7 - i : i));
          texto(BX - 16, BY + (7 - i) * S + S / 2 - FUENTE_H / 2, b, TENUE);
          b[0] = char('a' + (girado ? 7 - i : i));
          texto(BX + i * S + S / 2 - FUENTE_W / 2, BY + 8 * S + 1, b, TENUE);
      }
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
  texto(PX + 38, 10, "Retrofish", TEXTO, true);
  char b[64];
  texto_elo(b, sizeof b);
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
  if (aj.evaluacion && Motor::jugadas()) {
      int v = Motor::evaluacion();
      if (v > 9000 || v < -9000) snprintf(b, sizeof b, "%s %c#", T(T_EVAL), v < 0 ? '-' : '+');
      else snprintf(b, sizeof b, "%s %c%d.%02d", T(T_EVAL), v < 0 ? '-' : '+', (v < 0 ? -v : v) / 100, (v < 0 ? -v : v) % 100);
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

// Lista de opciones dentro de una caja centrada sobre el tablero
static void lista(const char* titulo, const std::vector<std::string>& items, int activo, const std::vector<bool>& gris, const char* pie) {
  const int w = 320, h = 64 + int(items.size()) * 30 + (pie ? 24 : 0);
  const int x = BX + 4 * S - w / 2, y = BY + 4 * S - h / 2;
  caja(x, y, w, h);
  dibujar_pez(x + 16, y + 12, 2);
  texto(x + 54, y + 16, titulo, TEXTO, true);
  for (size_t i = 0; i < items.size(); ++i) {
      int yy = y + 58 + int(i) * 30;
      if (int(i) == activo) rect(x + 10, yy - 4, w - 20, 26, OSCURA);
      texto(x + 24, yy, items[i].c_str(), gris[i] ? mezcla(PANEL, TENUE, 8) : (int(i) == activo ? TEXTO : TENUE));
  }
  if (pie) texto(x + 24, y + h - 30, pie, mezcla(PANEL, TENUE, 10));
}

static const int MENU_N = 8;
static void dibujar_menu() {
  char b[64]; texto_elo(b, sizeof b);
  std::vector<std::string> it = { T(T_M_SEGUIR), T(T_M_BLANCAS), T(T_M_NEGRAS), T(T_M_DEMO),
      std::string(b) + "   < >", T(T_M_BENCH), T(T_M_OPCIONES), T(T_M_CREDITOS) };
  std::vector<bool> g(MENU_N, false); g[0] = fin || !iniciada;
  lista("Retrofish", it, menu_i, g, menu_i == 4 ? T(T_ELO_NOTA) : nullptr);
}

static const int OPC_N = 8;
static std::string valor(const char* nombre, const char* v) { return std::string(nombre) + ":  < " + v + " >"; }
static void dibujar_opciones() {
  std::vector<std::string> it = {
      valor(T(T_O_TEMA), TEMAS[aj.tema].nombre[aj.idioma]),
      valor(T(T_O_JUGADAS), aj.ver_jugadas ? T(T_SI) : T(T_NO)),
      valor(T(T_O_COORD), aj.coordenadas ? T(T_SI) : T(T_NO)),
      valor(T(T_O_EVAL), aj.evaluacion ? T(T_SI) : T(T_NO)),
      valor(T(T_O_CORONAR), aj.auto_dama ? T(T_DAMA) : T(T_ELEGIR)),
      valor(T(T_O_IDIOMA), T(T_IDIOMA)),
      T(T_O_GIRAR), T(T_O_VOLVER) };
  lista(T(T_M_OPCIONES), it, opc_i, std::vector<bool>(OPC_N, false), nullptr);
}

static void dibujar_creditos() {
  const int w = 420, h = 300, x = BX + 4 * S - w / 2, y = BY + 4 * S - h / 2;
  caja(x, y, w, h);
  dibujar_pez(x + 16, y + 12, 2);
  texto(x + 54, y + 16, T(T_M_CREDITOS), TEXTO, true);
  char b[96];
  snprintf(b, sizeof b, "Retrofish %s · %s", VERSION, plataforma);
  int yy = y + 60;
  texto(x + 20, yy, b, ACENTO); yy += 24;
  snprintf(b, sizeof b, "%s Alejandro Clatza", T(T_POR));
  texto(x + 20, yy, b, TEXTO); yy += 22;
  texto(x + 20, yy, "github.com/clatza/retrofish", TENUE); yy += 20;
  texto(x + 20, yy, "clatza.github.io/retrofish", TENUE); yy += 30;
  texto(x + 20, yy, T(T_MOTOR), TEXTO); yy += 20;
  texto(x + 20, yy, "T. Romstad, M. Costalba, J. Kiiski,", TENUE); yy += 20;
  texto(x + 20, yy, "G. Linscott et al.", TENUE); yy += 26;
  texto(x + 20, yy, T(T_FUENTES), TENUE); yy += 20;
  texto(x + 20, yy, T(T_LIC), TENUE);
  texto(x + w - 20 - ancho_texto(T(T_VOLVER_B)), y + h - 28, T(T_VOLVER_B), mezcla(PANEL, TENUE, 10));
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

static std::string miles(unsigned long long n) {     // 1234567 -> 1,234,567
  std::string d = std::to_string(n), r;
  for (size_t i = 0; i < d.size(); ++i) {
      if (i && (d.size() - i) % 3 == 0) r += ',';
      r += d[i];
  }
  return r;
}

static void dibujar_bench() {
  const Motor::Bench& b = Motor::bench();
  for (int j = 0; j < P->alto; j += 40)
      for (int i = 0; i < P->ancho; i += 40)
          rect(i, j, 40, 40, ((i / 40 + j / 40) & 1) ? FONDO : mezcla(FONDO, OSCURA, 3));
  const int w = 480, h = 400, x = (P->ancho - w) / 2, y = (P->alto - h) / 2;
  caja(x, y, w, h);
  dibujar_pez(x + 20, y + 16, 3);
  texto(x + 80, y + 18, T(T_M_BENCH), TEXTO, true);
  char l[96];
  snprintf(l, sizeof l, "Stockfish 11 lite · %s", plataforma);
  texto(x + 80, y + 46, l, ACENTO);
  texto(x + 30, y + 86, T(T_B_NOTA), TENUE);
  // barra de avance
  const int bx = x + 30, by = y + 116, bw = w - 60, bh = 18;
  rect(bx, by, bw, bh, mezcla(PANEL, FONDO, 8));
  int hechas = b.terminado ? b.total : (b.posicion > 0 ? b.posicion - 1 : 0);
  if (b.total) rect(bx, by, bw * hechas / b.total, bh, OSCURA);
  marco(bx, by, bw, bh, 1, TENUE);
  unsigned long long nps = b.ms > 0 ? b.nodos * 1000ULL / (unsigned long long)b.ms : 0;
  int yy = y + 152;
  snprintf(l, sizeof l, "%-10s %d / %d", T(T_B_POS), b.posicion, b.total);
  texto(x + 30, yy, l, TEXTO); yy += 26;
  snprintf(l, sizeof l, "%-10s %s", T(T_B_NODOS), miles(b.nodos).c_str());
  texto(x + 30, yy, l, TEXTO); yy += 26;
  snprintf(l, sizeof l, "%-10s %lld.%01lld s", T(T_B_TIEMPO), b.ms / 1000, (b.ms % 1000) / 100);
  texto(x + 30, yy, l, TEXTO); yy += 26;
  snprintf(l, sizeof l, "%-10s %s", T(T_B_NPS), miles(nps).c_str());
  texto(x + 30, yy, l, b.terminado ? ACENTO : TEXTO); yy += 36;
  if (b.terminado) {
      bool ok = b.nodos == Motor::BENCH_FIRMA;
      if (ok) snprintf(l, sizeof l, "%s: %s", T(T_B_FIRMA), T(T_B_OK));
      else snprintf(l, sizeof l, "%s: %s %s", T(T_B_FIRMA), T(T_B_MAL), miles(Motor::BENCH_FIRMA).c_str());
      texto(x + 30, yy, l, ok ? ACENTO : ROJO); yy += 30;
      snprintf(l, sizeof l, "Retrofish %s · %s", VERSION, T(T_B_FOTO));
      texto(x + 30, yy, l, TENUE);
  }
  const char* pie = b.terminado ? T(T_VOLVER_B) : T(T_B_CANCELAR);
  texto(x + w - 24 - ancho_texto(pie), y + h - 30, pie, mezcla(PANEL, TENUE, 10));
}

static void dibujar_portada() {
  // tablero tenue de fondo
  for (int j = 0; j < P->alto; j += 40)
      for (int i = 0; i < P->ancho; i += 40)
          rect(i, j, 40, 40, ((i / 40 + j / 40) & 1) ? FONDO : mezcla(FONDO, OSCURA, 3));
  dibujar_pez(P->ancho / 2 - 64, 44, 8);
  centrado(184, "Retrofish", TEXTO, true);
  char b[96];
  snprintf(b, sizeof b, "%s %s", T(T_PORTADA), plataforma);
  centrado(220, b, ACENTO);
  snprintf(b, sizeof b, "%s Alejandro Clatza", T(T_POR));
  centrado(262, b, TEXTO);
  centrado(284, "github.com/clatza/retrofish", TENUE);
  if ((cuadros / 30) & 1) centrado(350, T(T_PULSA), TEXTO, true);
  snprintf(b, sizeof b, "%s · GPLv3", VERSION);
  centrado(440, b, mezcla(FONDO, TENUE, 9));
}

bool dibujar(Pantalla& p) {
  if (!sucio) return false;
  sucio = false;
  P = &p;
  rect(0, 0, p.ancho, p.alto, FONDO);
  if (modo == PORTADA) { dibujar_portada(); return true; }
  if (modo == BENCH) { dibujar_bench(); return true; }
  dibujar_tablero();
  dibujar_panel();
  if (modo == MENU) dibujar_menu();
  else if (modo == OPCIONES) dibujar_opciones();
  else if (modo == CREDITOS) dibujar_creditos();
  else if (modo == CORONAR) dibujar_coronar();
  else if (fin) dibujar_fin();
  return true;
}

// ---------------------------------------------------------------- lógica
void iniciar(const char* nombre_plataforma) {
  plataforma = nombre_plataforma;
  extra = utf8(FUENTE_EXTRA);
  aplicar_tema(aj.tema);
  modo = PORTADA; menu_i = 1; sucio = true;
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
          if (j.promocion) {
              if (aj.auto_dama) {
                  for (const auto& k : destinos)
                      if (k.hasta == cursor && k.promocion == 5) { Motor::jugar(k); tras_jugada(); return; }
              }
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

// Elo: de 50 en 50 entre ELO_MIN y ELO_MAX; después de ELO_MAX viene "sin límite" (0)
static void cambiar_elo(int d) {
  int e = aj.elo ? aj.elo : Motor::ELO_MAX + 50;
  e += d * 50;
  if (e < Motor::ELO_MIN) e = Motor::ELO_MIN;
  if (e > Motor::ELO_MAX + 50) e = Motor::ELO_MAX + 50;
  aj.elo = e > Motor::ELO_MAX ? 0 : e;
}

static int lr(uint32_t b) { return (b & B_DER) ? 1 : (b & B_IZQ) ? -1 : 0; }

void cuadro(uint32_t b) {
  ++cuadros;
  if (b) sucio = true;

  switch (modo) {
  case PORTADA:
      if (cuadros % 30 == 0) sucio = true;           // parpadeo de "Pulsa START"
      if (b & (B_START | B_A)) { modo = MENU; menu_i = 1; }
      return;

  case MENU:
      if (b & B_ARRIBA) menu_i = (menu_i + MENU_N - 1) % MENU_N;
      if (b & B_ABAJO) menu_i = (menu_i + 1) % MENU_N;
      if (menu_i == 4 && lr(b)) cambiar_elo(lr(b));
      if (b & B_A) {
          switch (menu_i) {
          case 0: if (iniciada && !fin) modo = JUEGO; break;
          case 1: nueva(true, false); break;
          case 2: nueva(false, false); break;
          case 3: nueva(true, true); break;
          case 5: Motor::bench_iniciar(); modo = BENCH; bench_pos_vista = -1; break;
          case 6: modo = OPCIONES; opc_i = 0; break;
          case 7: modo = CREDITOS; break;
          }
      }
      if ((b & (B_B | B_START)) && iniciada && !fin) modo = JUEGO;
      return;

  case OPCIONES: {
      if (b & B_ARRIBA) opc_i = (opc_i + OPC_N - 1) % OPC_N;
      if (b & B_ABAJO) opc_i = (opc_i + 1) % OPC_N;
      int d = lr(b);
      if (!d && (b & B_A) && opc_i < 6) d = 1;
      if (d) switch (opc_i) {
          case 0: aj.tema = (aj.tema + N_TEMAS + d) % N_TEMAS; aplicar_tema(aj.tema); break;
          case 1: aj.ver_jugadas = !aj.ver_jugadas; break;
          case 2: aj.coordenadas = !aj.coordenadas; break;
          case 3: aj.evaluacion = !aj.evaluacion; break;
          case 4: aj.auto_dama = !aj.auto_dama; break;
          case 5: aj.idioma ^= 1; break;
      }
      if ((b & B_A) && opc_i == 6) girado = !girado;
      if (((b & B_A) && opc_i == 7) || (b & (B_B | B_START))) modo = MENU;
      return;
  }

  case CREDITOS:
      if (b & (B_A | B_B | B_START)) modo = MENU;
      return;

  case BENCH: {
      const Motor::Bench& r = Motor::bench();
      if (r.corriendo) {
          if (b & B_B) { Motor::bench_cancelar(); modo = MENU; return; }
          Motor::bench_paso();
          // solo se redibuja al cambiar de posición, para no restarle CPU a la medición
          int vista = r.posicion * 2 + (r.terminado ? 1 : 0);
          if (vista != bench_pos_vista) { bench_pos_vista = vista; sucio = true; }
      } else if (b & (B_A | B_B | B_START)) modo = MENU;
      return;
  }

  case CORONAR: {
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

  case JUEGO:
      break;
  }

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
      if (!Motor::pensando()) { Motor::pensar(aj.elo); sucio = true; }
      else if (Motor::listo()) {
          Motor::jugar(Motor::mejor());
          tras_jugada();
          if (demo) espera = 40;
          sucio = true;
      } else if (cuadros % 30 == 0) sucio = true;   // refresca el contador de nodos
  }
}

}
