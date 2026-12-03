#ifndef STRUCT_H
#define STRUCT_H

#define NAME_LEN 30

typedef struct Position {
    int x;
    int y;
} Position;

typedef struct TypeEffect {
    char atkName[NAME_LEN];
    char defName[NAME_LEN];
    double multiplier;
} TypeEffect;

typedef struct Type {
    char name[NAME_LEN]; 
    TypeEffect effects[19];
} Type;

typedef enum MoveCategory {
    PHYSICAL,
    SPECIAL
} MoveCategory;

typedef struct Move {
    char name[NAME_LEN];
    Type type;
    MoveCategory category;
    double power;
    int range;
} Move;

typedef struct Pokemon {
    char name[NAME_LEN];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct Player {
    char name[NAME_LEN];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct RoundLog {
    int roundNumber;
    char summary[200];
} RoundLog;

#endif