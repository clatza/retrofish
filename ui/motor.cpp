/*
  Retrofish · interfaz común · motor (ver motor.h)
  Licencia: GPLv3 (deriva de Stockfish).
*/
#include "motor.h"
#include <cmath>
#include <deque>
#include <memory>
#include <iostream>
#include <sstream>
#include <streambuf>

#include "bitboard.h"
#include "endgame.h"
#include "movegen.h"
#include "position.h"
#include "search.h"
#include "thread.h"
#include "tt.h"
#include "uci.h"
#include "retrofish.h"

namespace PSQT { void init(); }
std::vector<std::string> setup_bench(const Position&, std::istream&);   // benchmark.cpp

namespace Motor {

static const char* INICIAL = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// Fuerza: Elo nominal de Stockfish (UCI_Elo, 1350 a 2850) o 0 = sin límite.
// Presupuesto de nodos por jugada: de 5,000 (1350) a 240,000 (sin límite), creciendo en escala geométrica.
unsigned nodos_para(int elo) {
  if (elo <= 0 || elo > ELO_MAX) return 240000;
  if (elo < ELO_MIN) elo = ELO_MIN;
  double t = double(elo - ELO_MIN) / (ELO_MAX - ELO_MIN);
  return unsigned(5000.0 * std::pow(40.0, t));
}

static std::unique_ptr<std::deque<StateInfo>> estados;
static Position pos;
static std::vector<Move> historia;
static std::vector<Key> claves;
static std::vector<std::string> san;
static bool buscando = false;
static int eval_blancas = 0;

struct Nulo : std::streambuf { int overflow(int c) override { return c; } };
static Nulo nulo;


void iniciar() {
  std::cout.rdbuf(&nulo);          // las líneas "info" y "bestmove" no hacen falta
  UCI::init(Options);
  PSQT::init();
  Bitboards::init();
  Position::init();
  Bitbases::init();
  Endgames::init();
  Threads.set(1);
  nueva_partida();
}

static void reiniciar_posicion() {
  estados.reset(new std::deque<StateInfo>(1));
  pos.set(INICIAL, false, &estados->back(), Threads.main());
  claves.assign(1, pos.key());
}

void nueva_partida() {
  detener();
  Search::clear();
  historia.clear();
  san.clear();
  eval_blancas = 0;
  reiniciar_posicion();
}

int jugadas() { return int(historia.size()); }

int pieza(int s) { return int(pos.piece_on(Square(s))); }
bool turno_blancas() { return pos.side_to_move() == WHITE; }
bool en_jaque() { return pos.checkers() != 0; }
int casilla_rey(bool blancas) { return int(pos.square<KING>(blancas ? WHITE : BLACK)); }

static Jugada a_jugada(Move m) {
  Jugada j;
  j.desde = from_sq(m);
  j.hasta = to_sq(m);
  j.promocion = type_of(m) == PROMOTION ? int(promotion_type(m)) : 0;
  j.codigo = int(m);
  if (type_of(m) == CASTLING)        // el rey "captura" su torre: se muestra el destino real del rey
      j.hasta = j.hasta > j.desde ? j.desde + 2 : j.desde - 2;
  return j;
}

std::vector<Jugada> legales_desde(int casilla) {
  std::vector<Jugada> v;
  for (const auto& m : MoveList<LEGAL>(pos))
      if (from_sq(m) == Square(casilla))
          v.push_back(a_jugada(m));
  return v;
}

static std::string nombre_casilla(Square s) {
  return std::string(1, char('a' + file_of(s))) + char('1' + rank_of(s));
}

// Notación algebraica estándar (sin el sufijo de jaque, que se añade después)
static std::string a_san(Move m) {
  Square de = from_sq(m), a = to_sq(m);
  if (type_of(m) == CASTLING) return a > de ? "O-O" : "O-O-O";
  PieceType pt = type_of(pos.piece_on(de));
  bool captura = pos.capture(m);
  std::string s;
  if (pt == PAWN) {
      if (captura) s += char('a' + file_of(de)), s += 'x';
      s += nombre_casilla(a);
      if (type_of(m) == PROMOTION) s += '=', s += " PNBRQK"[promotion_type(m)];
      return s;
  }
  s += " PNBRQK"[pt];
  bool otra = false, misma_col = false, misma_fila = false;
  for (const auto& o : MoveList<LEGAL>(pos)) {
      Move om = o;
      if (om == m || to_sq(om) != a || from_sq(om) == de) continue;
      if (type_of(pos.piece_on(from_sq(om))) != pt) continue;
      otra = true;
      if (file_of(from_sq(om)) == file_of(de)) misma_col = true;
      if (rank_of(from_sq(om)) == rank_of(de)) misma_fila = true;
  }
  if (otra) {
      if (!misma_col) s += char('a' + file_of(de));
      else if (!misma_fila) s += char('1' + rank_of(de));
      else s += nombre_casilla(de);
  }
  if (captura) s += 'x';
  s += nombre_casilla(a);
  return s;
}

void jugar(const Jugada& j) {
  Move m = Move(j.codigo);
  std::string s = a_san(m);
  estados->emplace_back();
  pos.do_move(m, estados->back());
  historia.push_back(m);
  claves.push_back(pos.key());
  if (pos.checkers()) s += MoveList<LEGAL>(pos).size() ? "+" : "#";
  san.push_back(s);
}

void deshacer(int medias) {
  detener();
  eval_blancas = 0;
  while (medias-- > 0 && !historia.empty()) {
      pos.undo_move(historia.back());
      estados->pop_back();
      historia.pop_back();
      claves.pop_back();
      san.pop_back();
  }
}

Estado estado() {
  if (!MoveList<LEGAL>(pos).size()) return pos.checkers() ? MATE : AHOGADO;
  if (pos.rule50_count() >= 100) return TABLAS_50;
  int veces = 0;
  for (Key k : claves) veces += (k == pos.key());
  if (veces >= 3) return TABLAS_REPETICION;
  // Material insuficiente: solo reyes, o rey y una pieza menor contra rey
  if (!pos.pieces(PAWN) && pos.count<ALL_PIECES>() <= 3
      && pos.non_pawn_material() <= BishopValueMg)
      return TABLAS_MATERIAL;
  return JUEGA;
}

const std::vector<std::string>& notacion() { return san; }

bool ultima(int& desde, int& hasta) {
  if (historia.empty()) return false;
  Jugada j = a_jugada(historia.back());
  desde = j.desde; hasta = j.hasta;
  return true;
}

void pensar(int elo) {
  detener();
  bool limitar = elo >= ELO_MIN && elo <= ELO_MAX;
  Options["UCI_LimitStrength"] = std::string(limitar ? "true" : "false");
  if (limitar) Options["UCI_Elo"] = std::to_string(elo);

  // Stockfish se queda con la lista de estados: se le pasa una copia reconstruida
  StateListPtr copia(new std::deque<StateInfo>(1));
  Position p;
  p.set(INICIAL, false, &copia->back(), Threads.main());
  for (Move m : historia) {
      copia->emplace_back();
      p.do_move(m, copia->back());
  }
  Search::LimitsType limites;
  limites.startTime = now();
  limites.nodes = nodos_para(elo);
  RF_ui_done = false;
  buscando = true;
  Threads.start_thinking(p, copia, limites);
}

bool pensando() { return buscando; }

bool listo() {
  if (buscando && RF_ui_done) {
      Threads.main()->wait_for_search_finished();
      buscando = false;
      int v = RF_ui_score * 100 / PawnValueEg;
      eval_blancas = pos.side_to_move() == WHITE ? v : -v;
      return true;
  }
  return false;
}

Jugada mejor() { return a_jugada(Move(RF_ui_bestmove)); }

void detener() {
  if (!buscando) return;
  Threads.stop = true;
  Threads.main()->wait_for_search_finished();
  buscando = false;
  RF_ui_done = false;
}

unsigned long long nodos() { return Threads.nodes_searched(); }

int evaluacion() { return eval_blancas; }

// ---------------------------------------------------------------- benchmark

static Bench estado_bench;
static std::vector<std::string> ordenes;
static size_t orden_i = 0;
static bool bench_buscando = false;
static TimePoint inicio_busqueda = 0;
static StateListPtr bench_estados;
static Position bench_pos;

const Bench& bench() { return estado_bench; }

void bench_iniciar() {
  detener();
  Options["UCI_LimitStrength"] = std::string("false");
  std::istringstream args("1 1 13");
  ordenes = ::setup_bench(pos, args);
  orden_i = 0;
  estado_bench = Bench();
  for (const auto& o : ordenes) if (o.compare(0, 3, "go ") == 0) estado_bench.total++;
  estado_bench.corriendo = true;
  bench_buscando = false;
}

void bench_cancelar() {
  if (bench_buscando) { Threads.stop = true; Threads.main()->wait_for_search_finished(); }
  bench_buscando = false;
  estado_bench.corriendo = false;
  Options["UCI_Chess960"] = std::string("false");
  Search::clear();
}

// Avanza el benchmark: ejecuta órdenes hasta lanzar la siguiente búsqueda o terminar.
// El tiempo es la suma de las búsquedas (como en el bench original, sin contar la interfaz).
bool bench_paso() {
  Bench& b = estado_bench;
  if (!b.corriendo) return false;
  if (bench_buscando) {
      if (!RF_ui_done) return true;
      Threads.main()->wait_for_search_finished();
      b.ms += now() - inicio_busqueda;
      b.nodos += Threads.nodes_searched();
      bench_buscando = false;
      return true;                      // un cuadro libre para refrescar la pantalla
  }
  while (orden_i < ordenes.size()) {
      std::istringstream is(ordenes[orden_i++]);
      std::string t;
      is >> t;
      if (t == "setoption") {           // setoption name <nombre> value <valor>
          std::string nombre, valor, w;
          is >> w;
          while (is >> w && w != "value") nombre += (nombre.empty() ? "" : " ") + w;
          while (is >> w) valor += (valor.empty() ? "" : " ") + w;
          if (Options.count(nombre)) Options[nombre] = valor;
      }
      else if (t == "ucinewgame") Search::clear();
      else if (t == "position") {       // position fen <fen> [moves ...]
          std::string w, fen;
          is >> w;
          while (is >> w && w != "moves") fen += w + " ";
          bench_estados = StateListPtr(new std::deque<StateInfo>(1));
          bench_pos.set(fen, Options["UCI_Chess960"], &bench_estados->back(), Threads.main());
          while (is >> w) {
              Move m = UCI::to_move(bench_pos, w);
              if (m == MOVE_NONE) break;
              bench_estados->emplace_back();
              bench_pos.do_move(m, bench_estados->back());
          }
      }
      else if (t == "go") {             // go depth 13
          std::string w; int prof = 13;
          is >> w >> prof;
          Search::LimitsType limites;
          limites.startTime = inicio_busqueda = now();
          limites.depth = prof;
          RF_ui_done = false;
          b.posicion++;
          bench_buscando = true;
          Threads.start_thinking(bench_pos, bench_estados, limites);
          return true;
      }
  }
  b.corriendo = false;
  b.terminado = true;
  Search::clear();
  return false;
}

}
