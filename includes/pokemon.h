#ifndef POKEMON_H
#define POKEMON_H

#include <stdbool.h>

// Les types des cartes
typedef enum {
    FEU,
    EAU,
    PLANTE
} Type;

// Structure Pokemon
typedef struct {
    char nom[50];
    int pvMax;
    int pv;
    int attaque;
    Type type;
} Pokemon;

// Prototypes des fonctions
Pokemon creerPokemon(const char *nom, int pvMax, int attaque, Type type);

int calculerDegats(Pokemon attaquant, Pokemon cible);

bool attaquer(Pokemon *attaquant, Pokemon *cible);

char *combat(Pokemon *pokemon1, Pokemon *pokemon2);

bool estKO(const Pokemon *pokemon);
const char *nomType(Type type);

#endif
