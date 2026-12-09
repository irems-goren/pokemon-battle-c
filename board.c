#include <stdio.h>
#include "functions.h"

void printBoard(Player *Player1, Player *Player2) {
    char board[10][10];

    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            board[y][x] = '.';
        }
    }

    board[Player1->position.y][Player1->position.x] = '1';
    board[Player2->position.y][Player2->position.x] = '2';

    printf("  ");

    for (int x = 0; x < 10; x++) {
        printf("%d ", x);
    }

    printf("\n");

    for (int y = 0; y < 10; y++) {
        printf("%d ", y);

        for (int x = 0; x < 10; x++) {
            printf("%c ", board[y][x]);
        }

        printf("\n");
    }

    Pokemon *activePokemon1 = &Player1->Pokemons[Player1->currentIndex - 1];
    Pokemon *activePokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

    printf("\nPlayer 1: %s\n", Player1->name);
    printf("Active Pokemon: %s\n", activePokemon1->name);
    printf("HP: %d/%d\n", activePokemon1->currentHP, activePokemon1->maxHP);
    printf("Position: (%d, %d)\n", Player1->position.x, Player1->position.y);

    printf("\nPlayer 2: %s\n", Player2->name);
    printf("Active Pokemon: %s\n", activePokemon2->name);
    printf("HP: %d/%d\n", activePokemon2->currentHP, activePokemon2->maxHP);
    printf("Position: (%d, %d)\n", Player2->position.x, Player2->position.y);

    int distance = calculateDistance(Player1->position, Player2->position);
    printf("Distance between players: %d\n", distance);
}