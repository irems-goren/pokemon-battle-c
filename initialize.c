#include "functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void initializeTypes(Type Types[TYPE_COUNT]) {
    FILE *file = fopen("types.txt", "r");

    if(file == NULL) {
        fprintf(stderr, "Error: Could not open types.txt\n");
        exit(EXIT_FAILURE);
    }

    for(int i = 0; i < TYPE_COUNT; i++) {
        if(fscanf(file, "%29s", Types[i].name) != 1) {
            fprintf(stderr, "Error: Could not read type name\n");
            fclose(file);
            exit(EXIT_FAILURE);
        }

        for(int j = 0; j < TYPE_COUNT; j++) {
            char defName[NAME_LEN];
            double multiplier;

            if(fscanf(file, "%29s %lf", defName, &multiplier) != 2) {
                fprintf(stderr, "Error: Could not read type effect\n");
                fclose(file);
                exit(EXIT_FAILURE);
            }

            strcpy(Types[i].effects[j].atkName, Types[i].name);
            strcpy(Types[i].effects[j].defName, defName);
            Types[i].effects[j].multiplier = multiplier;
        }

        strcpy(Types[i].effects[TYPE_COUNT].atkName, Types[i].name);
        strcpy(Types[i].effects[TYPE_COUNT].defName, "None");
        Types[i].effects[TYPE_COUNT].multiplier = 1.0;
    }

    fclose(file);
}

Move *initializeMoves(Type Types[TYPE_COUNT], int *moveCount) {
    FILE *file = fopen("moves.txt", "r");

    if(file == NULL) {
        fprintf(stderr, "Error: Could not open moves.txt\n");
        exit(EXIT_FAILURE);
    }

    char line[100];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        count++;
    }
    
    *moveCount = count;

    if (*moveCount < 4) {
        fprintf(stderr, "Error: Not enough move data\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    Move *Moves = malloc(*moveCount * sizeof(Move));

    if (Moves == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    rewind(file);

    for (int i = 0; i < *moveCount; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            fprintf(stderr, "Error: Could not read move data\n");
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        char moveName[NAME_LEN];
        char typeName[NAME_LEN];
        char categoryName[NAME_LEN];
        double power;

        if (sscanf(line, "%29s %29s %29s %lf",
                moveName, typeName, categoryName, &power) != 4) {
            fprintf(stderr, "Error: Invalid move data\n");
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        strcpy(Moves[i].name, moveName);
        Moves[i].power = power;

        int typeFound = 0;

        for (int j = 0; j < TYPE_COUNT; j++) {
            if (strcmp(Types[j].name, typeName) == 0) {
                Moves[i].type = Types[j];
                typeFound = 1;
                break;
            }
        }

        if (typeFound == 0) {
            fprintf(stderr, "Error: Unknown move type\n");
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        if (strcmp(categoryName, "Physical") == 0) {
            Moves[i].category = PHYSICAL;
            Moves[i].range = 2;
        }
        else if (strcmp(categoryName, "Special") == 0) {
            Moves[i].category = SPECIAL;
            Moves[i].range = 4;
        }
        else {
            fprintf(stderr, "Error: Unknown move category\n");
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }
    }

    fclose(file);

    return Moves;
}

Pokemon *initializePokemons(Type Types[TYPE_COUNT], Move *Moves, int moveCount, int *pokemonCount) {
    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open pokemon.txt\n");
        free(Moves); // ayrılmış Moves belleğini temizle
        exit(EXIT_FAILURE);
    }

    if (Moves == NULL || moveCount < 4) {
        fprintf(stderr, "Error: Invalid move data\n");
        fclose(file);
        free(Moves);
        exit(EXIT_FAILURE);
    }

    char line[200];
    int count = 0;

    // dosyadaki Pokemon sayısını buluyoruz
    while (fgets(line, sizeof(line), file) != NULL) {
        count++;
    }

    *pokemonCount = count;

    // her oyuncuya 6 benzersiz Pokemon atanabilmesi için en az 6 Pokemon olmalı
    if (*pokemonCount < 6) {
        fprintf(stderr, "Error: Not enough Pokemon data\n");
        fclose(file);
        free(Moves);
        exit(EXIT_FAILURE);
    }

    // her Pokemon için bellekte yer ayırıyoruz
    Pokemon *Pokemons = malloc(*pokemonCount * sizeof(Pokemon));

    if (Pokemons == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        free(Moves);
        exit(EXIT_FAILURE);
    }

    rewind(file); // dosyayı başa alma

    Type noneType; // None türünü hazırla
    strcpy(noneType.name, "None");

    for (int i = 0; i < TYPE_COUNT + 1; i++) {
        strcpy(noneType.effects[i].atkName, "None");

        if (i < TYPE_COUNT) {
            strcpy(noneType.effects[i].defName, Types[i].name);
        }
        else {
            strcpy(noneType.effects[i].defName, "None");
        }

        noneType.effects[i].multiplier = 1.0;
    }

    for (int i = 0; i < *pokemonCount; i++) {

        if (fgets(line, sizeof(line), file) == NULL) {
            fprintf(stderr, "Error: Could not read Pokemon data\n");
            free(Pokemons);
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        char pokemonName[NAME_LEN];
        char type1Name[NAME_LEN];
        char type2Name[NAME_LEN];

        int hp, attack, defense, spAtk, spDef, speed;

        if (sscanf(line, "%29s %29s %29s %d %d %d %d %d %d",
                pokemonName, type1Name, type2Name,
                &hp, &attack, &defense, &spAtk, &spDef, &speed) != 9) {
            fprintf(stderr, "Error: Invalid Pokemon data\n");
            free(Pokemons);
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        strcpy(Pokemons[i].name, pokemonName);

        // Pokemon'un türlerini Types dizisinde arıyoruz
        int type1Found = 0;
        int type2Found = 0;

        for (int j = 0; j < TYPE_COUNT; j++) {
            if (strcmp(Types[j].name, type1Name) == 0) {
                Pokemons[i].types[0] = Types[j];
                type1Found = 1;
            }

            if (strcmp(Types[j].name, type2Name) == 0) {
                Pokemons[i].types[1] = Types[j];
                type2Found = 1;
            }
        }

        // ikinci türü olmayan Pokemon'lara None atıyoruz
        if (strcmp(type2Name, "-") == 0) {
            Pokemons[i].types[1] = noneType;
            type2Found = 1;
        }

        if (type1Found == 0 || type2Found == 0) {
            fprintf(stderr, "Error: Unknown Pokemon type\n");
            free(Pokemons);
            free(Moves);
            fclose(file);
            exit(EXIT_FAILURE);
        }

        Pokemons[i].maxHP = hp;
        Pokemons[i].currentHP = hp;
        Pokemons[i].attack = attack;
        Pokemons[i].defense = defense;
        Pokemons[i].spAtk = spAtk;
        Pokemons[i].spDef = spDef;
        Pokemons[i].speed = speed;

        // her Pokemon'a 4 farklı hareket atamamız gerek
        int selectedMoves[4];

        for (int k = 0; k < 4; k++) {
            int moveIndex;
            int alreadySelected;

            do {
                moveIndex = rand() % moveCount;
                alreadySelected = 0;

                // seçilen hareket daha önce kullanılmış mı?
                for (int j = 0; j < k; j++) {
                    if (selectedMoves[j] == moveIndex) {
                        alreadySelected = 1;
                        break;
                    }
                }

            } while (alreadySelected == 1);

            selectedMoves[k] = moveIndex;
            Pokemons[i].moves[k] = Moves[moveIndex];
        }
    }

    fclose(file);

    return Pokemons;
}

void initializePlayer(Player *player, const char *name, Pokemon *Pokemons, int pokemonCount, int x, int y) {
    
    if (Pokemons == NULL || pokemonCount < 6) {
        fprintf(stderr, "Error: Invalid Pokemon data\n");
        exit(EXIT_FAILURE);
    }

    strcpy(player->name, name); // oyuncu ismini ve konumunu ayarla

    player->position.x = x;
    player->position.y = y;

    int selectedPokemons[6];

    for (int k = 0; k < 6; k++) {
        int pokemonIndex;
        int alreadySelected;

        do {
            pokemonIndex = rand() % pokemonCount;
            alreadySelected = 0;

            // seçilen Pokemon daha önce kullanılmış mı?
            for (int j = 0; j < k; j++) {
                if (selectedPokemons[j] == pokemonIndex) {
                    alreadySelected = 1;
                    break;
                }
            }

        } while (alreadySelected == 1);

        selectedPokemons[k] = pokemonIndex;
        player->Pokemons[k] = Pokemons[pokemonIndex];
    }

    player->currentIndex = 1;
}

void initialize(Type Types[TYPE_COUNT], Move **Moves, int *moveCount,
                Pokemon **Pokemons, int *pokemonCount,
                Player *Player1, Player *Player2) {

    srand(time(NULL)); // her seferinde ayni Pokemonlar gelmesin diye

    initializeTypes(Types);
    *Moves = initializeMoves(Types, moveCount);
    *Pokemons = initializePokemons(Types, *Moves, *moveCount, pokemonCount);

    initializePlayer(Player1, "Player 1", *Pokemons, *pokemonCount, 0, 4);
    initializePlayer(Player2, "Player 2", *Pokemons, *pokemonCount, 9, 4);
}

// oyun sonunda dinamik dizilerin belleğini temizler
void freeMemory(Move *Moves, Pokemon *Pokemons) {
    free(Moves);
    free(Pokemons);
}