
#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

// oynanabilecek Pokemon kaldı mı?
int hasPokemon(Player *player) {
    for (int i = 0; i < 6; i++) {
        if (player->Pokemons[i].currentHP > 0) {
            return 1;
        }
    }

    return 0;
}

void game(Player *Player1, Player *Player2) {

    RoundLog *history = NULL;
    int historyCount = 0;
    int roundNumber = 1;

    // oynanabilecek Pokemon varsa oyun devam eder
    while (hasPokemon(Player1) && hasPokemon(Player2)) {

        // yeni tur için geçmiş dizisini bir eleman büyüt
        RoundLog *newHistory = realloc(history, (historyCount + 1) * sizeof(RoundLog));

        if (newHistory == NULL) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            free(history);
            exit(EXIT_FAILURE);
        }

        history = newHistory;

        // tur tamamlanmadıysa geçmişe ekleme
        int roundCompleted = playRound(Player1, Player2,
                                       &history[historyCount], roundNumber);

        if (roundCompleted == 0) {
            printf("\nGame interrupted.\n");
            break;
        }

        historyCount++;
        roundNumber++;
    }

    // kim kazandı?
    if (!hasPokemon(Player1) && hasPokemon(Player2)) {
        printf("\n%s wins!\n", Player2->name);
    }
    else if (!hasPokemon(Player2) && hasPokemon(Player1)) {
        printf("\n%s wins!\n", Player1->name);
    }
    else if (!hasPokemon(Player1) && !hasPokemon(Player2)) {
        printf("\nThe game is a draw!\n");
    }

    // oyun boyunca tamamlanan turların geçmişini yazdır
    printf("\nBattle History:\n");

    for (int i = 0; i < historyCount; i++) {
        printf("Round %d: %s\n",
               history[i].roundNumber,
               history[i].summary);
    }

    // geçmiş için ayrılan belleği serbest bırak
    free(history);
}