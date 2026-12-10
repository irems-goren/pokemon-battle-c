#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "struct.h"

int calculateDistance(Position p1, Position p2);

void initializeTypes(Type Types[TYPE_COUNT]);
Move *initializeMoves(Type Types[TYPE_COUNT], int *moveCount);
Pokemon *initializePokemons(Type Types[TYPE_COUNT], Move *Moves, int moveCount, int *pokemonCount);

void initialize(Type Types[TYPE_COUNT], Move **Moves, int *moveCount,
                Pokemon **Pokemons, int *pokemonCount,
                Player *Player1, Player *Player2);

// initialize() içinde aynı işlemleri iki oyuncu için tekrar yazmamak için
void initializePlayer(Player *player, const char *name, Pokemon *Pokemons, int pokemonCount, int x, int y);

void printBoard(Player *Player1, Player *Player2);

int applyDamage(Player *attacker, Player *defender, int moveIndex);

int playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber);

void game(Player *Player1, Player *Player2);

// dinamik olarak ayrılan Moves ve Pokemons dizilerini serbest bırakır
void freeMemory(Move *Moves, Pokemon *Pokemons);

#endif