#include <stdio.h>
#include <string.h>
#include "functions.h"

// kullanıcının sayı dışında fazladan karakter girip girmediğini kontrol eder
int getIntInput(int *value) {
    char input[100];
    char extra;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    int length = strlen(input);

    // giriş satırı tamamen okunmadıysa kalan kısmı temizle
    if (length == 0 || input[length - 1] != '\n') {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF);

        return 0;
    }

    if (sscanf(input, " %d %c", value, &extra) != 1) {
        return 0;
    }

    return 1;
}

// kullanıcıdan iki koordinatı birlikte alır
int getPositionInput(Position *position) {
    char input[100];
    char extra;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return -1;
    }

    int length = strlen(input);

    if (length == 0 || input[length - 1] != '\n') {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF);

        return 0;
    }

    if (sscanf(input, " %d %d %c",
               &position->x, &position->y, &extra) != 2) {
        return 0;
    }

    return 1;
}

int playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber) {

    printBoard(Player1, Player2);

    Player *players[2] = {Player1, Player2};

    int actions[2];
    int moveChoice[2] = {-1, -1};
    int switchChoice[2] = {-1, -1};

    int originalIndex[2];

    Position target[2];

    char actionSummary[2][100];

    // oyuncuların o an kullandığı Pokemon indekslerini al
    for (int i = 0; i < 2; i++) {
        originalIndex[i] = players[i]->currentIndex;
    }

    // oyuncuların yapacağı işlemi seç
    for (int i = 0; i < 2; i++) {

        printf("\n%s, choose your action:\n", players[i]->name);
        printf("1 - Attack\n");
        printf("2 - Change Pokemon\n");
        printf("3 - Move\n");

        do {
            printf("Please select an action: ");

            int inputResult = getIntInput(&actions[i]);

            if (inputResult == -1) {
                return 0;
            }

            if (inputResult == 0) {
                printf("Invalid input. Please enter a number.\n\n");
                actions[i] = 0;
                continue;
            }

            if (actions[i] < 1 || actions[i] > 3) {
                printf("Invalid choice. Please try again.\n\n");
            }
            // geriye seçebileceği başka Pokemon kaldı mı?
            else if (actions[i] == 2) {
                int hasOtherPokemon = 0;

                for (int j = 0; j < 6; j++) {
                    if (j != players[i]->currentIndex - 1
                            && players[i]->Pokemons[j].currentHP > 0) {
                        hasOtherPokemon = 1;
                        break;
                    }
                }

                if (hasOtherPokemon == 0) {
                    printf("You have no other Pokemon available to switch to.\n");
                    printf("Please choose another action.\n\n");
                    actions[i] = 0;
                }
            }

        } while (actions[i] < 1 || actions[i] > 3);
    }

    // her oyuncu seçtiği işlemin ayrıntılarını kendi sırasında girer
    for (int i = 0; i < 2; i++) {

        if (actions[i] == 1) {

            Pokemon *activePokemon = &players[i]->Pokemons[players[i]->currentIndex - 1];

            printf("\n%s's moves:\n", activePokemon->name);

            for (int j = 0; j < 4; j++) {
                printf("%d - %s (range %d)\n", j + 1,
                       activePokemon->moves[j].name,
                       activePokemon->moves[j].range);
            }

            do {
                printf("Please select a move (1-4): ");

                int inputResult = getIntInput(&moveChoice[i]);

                if (inputResult == -1) {
                    return 0;
                }

                if (inputResult == 0) {
                    printf("Invalid input. Please enter a number.\n\n");
                    moveChoice[i] = 0;
                    continue;
                }

                if (moveChoice[i] < 1 || moveChoice[i] > 4) {
                    printf("Invalid choice. Please try again.\n\n");
                }

            } while (moveChoice[i] < 1 || moveChoice[i] > 4);

            // kullanıcı seçimini dizi indeksine çevir
            moveChoice[i]--;
        }

        else if (actions[i] == 2) {

            printf("\n%s's available Pokemons:\n", players[i]->name);

            for (int j = 0; j < 6; j++) {
                if (players[i]->Pokemons[j].currentHP > 0) {
                    printf("%d - %s (HP: %d/%d)\n", j + 1,
                           players[i]->Pokemons[j].name,
                           players[i]->Pokemons[j].currentHP,
                           players[i]->Pokemons[j].maxHP);
                }
            }

            do {
                printf("Please select a Pokemon to switch (1-6): ");

                int inputResult = getIntInput(&switchChoice[i]);

                if (inputResult == -1) {
                    return 0;
                }

                if (inputResult == 0) {
                    printf("Invalid input. Please enter a number.\n\n");
                    switchChoice[i] = 0;
                    continue;
                }

                if (switchChoice[i] < 1 || switchChoice[i] > 6) {
                    printf("Invalid choice. Please try again.\n\n");
                }
                else if (players[i]->Pokemons[switchChoice[i] - 1].currentHP <= 0) {
                    printf("Invalid choice. This Pokemon has fainted.\n\n");
                    switchChoice[i] = 0;
                }
                // seçili Pokemon'u tekrar seçemezsin
                else if (switchChoice[i] == players[i]->currentIndex) {
                    printf("Invalid choice. This Pokemon is already active.\n\n");
                    switchChoice[i] = 0;
                }

            } while (switchChoice[i] < 1 || switchChoice[i] > 6);
        }

        else if (actions[i] == 3) {

            do {
                printf("\n%s, enter target x and y: ", players[i]->name);

                int inputResult = getPositionInput(&target[i]);

                if (inputResult == -1) {
                    return 0;
                }

                if (inputResult == 0) {
                    printf("Invalid input. Please enter two numbers.\n");
                    continue;
                }

                if (target[i].x < 0 || target[i].x > 9
                        || target[i].y < 0 || target[i].y > 9) {
                    printf("Target must be inside the board.\n");
                    continue;
                }

                if (target[i].x == players[1 - i]->position.x
                        && target[i].y == players[1 - i]->position.y) {
                    printf("You cannot move to the opponent's cell.\n");
                    continue;
                }

                if (calculateDistance(players[i]->position, target[i]) == 0) {
                    printf("You are already at this position.\n");
                    continue;
                }

                if (calculateDistance(players[i]->position, target[i]) > 3) {
                    printf("You can move only 1 to 3 cells away.\n");
                    continue;
                }

                break;

            } while (1);
        }
    }

    // yeni Pokemon seçme
    for (int i = 0; i < 2; i++) {

        if (actions[i] == 2) {
            players[i]->currentIndex = switchChoice[i];

            printf("\n%s switched to %s.\n",
                   players[i]->name,
                   players[i]->Pokemons[players[i]->currentIndex - 1].name);

            sprintf(actionSummary[i], "%s switched to %s",
                    players[i]->name,
                    players[i]->Pokemons[players[i]->currentIndex - 1].name);
        }
    }

    // hıza göre hareket sırası belirleme
    int first = 0;
    int second = 1;

    Pokemon *pokemon1 = &Player1->Pokemons[Player1->currentIndex - 1];
    Pokemon *pokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

    if (pokemon2->speed > pokemon1->speed) {
        first = 1;
        second = 0;
    }

    int moved[2] = {0, 0};
    
    printf("\n");

    // önce hızlı Pokemon hareket etsin
    if (actions[first] == 3) {
        players[first]->position = target[first];
        moved[first] = 1;

        printf("%s moved to (%d, %d).\n",
               players[first]->name, target[first].x, target[first].y);
    }

    // yavaş Pokemon'un hedef hücresi doluysa no hareket
    if (actions[second] == 3) {

        if (target[second].x == players[first]->position.x
                && target[second].y == players[first]->position.y) {

            printf("%s could not move because the target cell is occupied.\n",
                   players[second]->name);
        }
        else {
            players[second]->position = target[second];
            moved[second] = 1;

            printf("%s moved to (%d, %d).\n",
                   players[second]->name,
                   target[second].x,
                   target[second].y);
        }
    }

    // hareket sonuçlarını RoundLog için kaydet
    for (int i = 0; i < 2; i++) {

        if (actions[i] == 3) {

            Pokemon *activePokemon = &players[i]->Pokemons[players[i]->currentIndex - 1];

            if (moved[i] == 1) {
                sprintf(actionSummary[i], "%s moved to (%d,%d)",
                        activePokemon->name, target[i].x, target[i].y);
            }
            else {
                sprintf(actionSummary[i], "%s could not move",
                        activePokemon->name);
            }
        }
    }

    // saldırı sırası belirleme
    pokemon1 = &Player1->Pokemons[Player1->currentIndex - 1];
    pokemon2 = &Player2->Pokemons[Player2->currentIndex - 1];

    first = 0;
    second = 1;

    if (pokemon2->speed > pokemon1->speed) {
        first = 1;
        second = 0;
    }

    // önce hızlı Pokemon saldırsın
    if (actions[first] == 1) {

        Pokemon *attacker = &players[first]->Pokemons[players[first]->currentIndex - 1];
        Move *selectedMove = &attacker->moves[moveChoice[first]];

        int damage = applyDamage(players[first],
                                 players[1 - first],
                                 moveChoice[first]);

        if (damage == -1) {
            sprintf(actionSummary[first], "%s used %s (out of range)",
                    attacker->name, selectedMove->name);
        }
        else {
            sprintf(actionSummary[first], "%s used %s (%d damage)",
                    attacker->name, selectedMove->name, damage);
        }
    }

    // Pokemon bayılıp yerine yenisi seçildiyse bu tur oynamaz sıra diğer oyuncuya geçer
    if (actions[second] == 1
        && players[second]->currentIndex == originalIndex[second]
        && players[second]->Pokemons[originalIndex[second] - 1].currentHP > 0) {

        Pokemon *attacker = &players[second]->Pokemons[players[second]->currentIndex - 1];
        Move *selectedMove = &attacker->moves[moveChoice[second]];

        int damage = applyDamage(players[second],
                                 players[1 - second],
                                 moveChoice[second]);

        if (damage == -1) {
            sprintf(actionSummary[second], "%s used %s (out of range)",
                    attacker->name, selectedMove->name);
        }
        else {
            sprintf(actionSummary[second], "%s used %s (%d damage)",
                    attacker->name, selectedMove->name, damage);
        }
    }
    else if (actions[second] == 1) {

        sprintf(actionSummary[second], "%s fainted before attacking",
                players[second]->Pokemons[originalIndex[second] - 1].name);
    }

    // roundLog içine tur özeti yazdır
    log->roundNumber = roundNumber;

    sprintf(log->summary, "%s - %s",
            actionSummary[0], actionSummary[1]);

    printf("\n");

    return 1;
}