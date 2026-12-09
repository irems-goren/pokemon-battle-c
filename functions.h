#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "struct.h"

int calculateDistance(Position p1, Position p2);

void initializeTypes(Type Types[TYPE_COUNT]);
Move *initializeMoves(Type Types[TYPE_COUNT], int *moveCount);
Pokemon *initializePokemons(Type Types[TYPE_COUNT], Move *Moves, int moveCount, int *pokemonCount);

#endif