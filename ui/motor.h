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

// Búsqueda: nivel 1..8. pensar() vuelve enseguida; listo() indica cuándo terminó.
void pensar(int nivel);
bool pensando();
bool listo();
Jugada mejor();
void detener();
unsigned long long nodos();
int evaluacion();               // centipeones desde el punto de vista de las blancas
int elo_nivel(int nivel);       // Elo nominal de Stockfish para el nivel (0 = sin límite)

}
