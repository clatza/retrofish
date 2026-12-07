/*
  Retrofish · interfaz común · motor
  Capa delgada sobre Stockfish 11 lite para las interfaces de cada consola:
  partida, jugadas legales, notación, fin de partida y búsqueda en segundo plano.
  Licencia: GPLv3 (deriva de Stockfish).
*/
#pragma once
#include <string>
#include <vector>

namespace Motor {

enum Estado { JUEGA, MATE, AHOGADO, TABLAS_50, TABLAS_REPETICION, TABLAS_MATERIAL };

// Pieza en una casilla (0..63, a1 = 0): 0 vacía, 1..6 blancas (P N B R Q K), 9..14 negras
int  pieza(int casilla);
bool turno_blancas();
bool en_jaque();
int  casilla_rey(bool blancas);

void iniciar();                 // una vez al arrancar
void nueva_partida();
int  jugadas();                 // número de medias jugadas hechas

// Jugadas legales desde una casilla: destino tal como lo ve el jugador (el enroque va a g1/c1)
struct Jugada { int desde, hasta, promocion, codigo; };   // promocion: 0, o 2..5 (N B R Q)
std::vector<Jugada> legales_desde(int casilla);
void jugar(const Jugada& j);
void deshacer(int medias);
Estado estado();
const std::vector<std::string>& notacion();     // jugadas en notación algebraica (SAN)
bool ultima(int& desde, int& hasta);            // casillas de la última jugada

// Búsqueda con fuerza limitada por Elo (UCI_Elo de Stockfish, ELO_MIN..ELO_MAX) o 0 = sin límite.
// pensar() vuelve enseguida; listo() indica cuándo terminó.
const int ELO_MIN = 1350, ELO_MAX = 2850;
unsigned nodos_para(int elo);
void pensar(int elo);
bool pensando();
bool listo();
Jugada mejor();
void detener();
unsigned long long nodos();
int evaluacion();               // centipeones desde el punto de vista de las blancas

// Benchmark estándar de Stockfish ("bench 1 1 13": 46 posiciones a profundidad 13), sin bloquear:
// bench_iniciar() lo prepara y bench_paso() se llama en cada cuadro hasta que devuelve false.
// La firma esperada (nodos totales) corresponde a la configuración lite de Retrofish.
const unsigned long long BENCH_FIRMA = 4319411;
struct Bench { int posicion = 0, total = 0; unsigned long long nodos = 0; long long ms = 0;
               bool corriendo = false, terminado = false; };
void bench_iniciar();
bool bench_paso();
void bench_cancelar();
const Bench& bench();

}
