#include <stdio.h>
#include <string.h>
#include "functions.h"

int calculateDistance(Position p1, Position p2) {
    int xDistance = p2.x - p1.x;
    int yDistance = p2.y -  p1.y;

    if (xDistance < 0) {
        xDistance = -xDistance;
    }

    if (yDistance < 0) {
        yDistance = -yDistance;
    }

    return xDistance + yDistance;
}

int applyDamage(Player *attacker, Player *defender, int moveIndex) {
    
    Pokemon *attackingPokemon = &attacker->Pokemons[attacker->currentIndex - 1];
    Pokemon *defendingPokemon = &defender->Pokemons[defender->currentIndex - 1];

    Move *selectedMove = &attackingPokemon->moves[moveIndex];
    
    int distance = calculateDistance(attacker->position, defender->position);

    if (distance > selectedMove->range) {
        printf("%s is out of range! (distance %d, range %d)\n",
                selectedMove->name, distance, selectedMove->range);
        return -1;
    }

    // hasar hesabında kullanılacak saldırı ve savunma değerleri
    double attackStat;
    double defenseStat;

    // savunan Pokemon'un türüne göre hasar çarpanları
    double typeEffect1 = 1.0;
    double typeEffect2 = 1.0;

    if (selectedMove->category == PHYSICAL) {
        attackStat = attackingPokemon->attack;
        defenseStat = defendingPokemon->defense;
    }
    else {
        attackStat = attackingPokemon->spAtk;
        defenseStat = defendingPokemon->spDef;
    }

    for (int i = 0; i < TYPE_COUNT + 1; i++) {
        if (strcmp(selectedMove->type.effects[i].defName, defendingPokemon->types[0].name) == 0) {
            typeEffect1 = selectedMove->type.effects[i].multiplier;
        }

        if (strcmp(selectedMove->type.effects[i].defName, defendingPokemon->types[1].name) == 0) {
            typeEffect2 = selectedMove->type.effects[i].multiplier;
        }
    }

    double stab = 1.0; // same type attack bonus

    if (strcmp(selectedMove->type.name, attackingPokemon->types[0].name) == 0 ||
        strcmp(selectedMove->type.name, attackingPokemon->types[1].name) == 0) {
        stab = 1.5;
    }

    double damage = selectedMove->power * (attackStat / defenseStat) * typeEffect1 * typeEffect2 * stab;
    
    int actualDamage = (int)damage;
    defendingPokemon->currentHP -= actualDamage;

    // 0 ve altında her türlü bayılacak zaten o yüzden her türlü 0 yazdır
    if (defendingPokemon->currentHP < 0) {
        defendingPokemon->currentHP = 0;
    }

    printf("%s used %s!\n", attackingPokemon->name, selectedMove->name);
    printf("Damage: %d\n", actualDamage);
    printf("%s HP: %d/%d\n", defendingPokemon->name,
                                defendingPokemon->currentHP,
                                    defendingPokemon->maxHP);

    if (defendingPokemon->currentHP <= 0) { // HP tam 0 olduğunda bayılsın
        printf("%s fainted!\n", defendingPokemon->name);

        int foundPokemon = 0;

        for (int i = 0; i < 6; i++) {
            if (defender->Pokemons[i].currentHP > 0) { // sadece gerçekten canlı olan Pokemon'u seç
                defender->currentIndex = i + 1;
                foundPokemon = 1;
                break;
            }
        }

        if (foundPokemon == 0) {
            printf("%s has no Pokemon left!\n", defender->name);
        }
    }
    
    return actualDamage;
}