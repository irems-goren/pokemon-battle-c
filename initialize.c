#include "functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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