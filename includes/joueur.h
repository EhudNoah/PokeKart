#ifndef JOUEUR_H
#define JOUEUR_H

#include <stdbool.h>
#include "pokemon.h"



#define TAILLE_EQUIPE 3

typedef struct {
    char nom[30];
    Pokemon equipe[TAILLE_EQUIPE];
} Joueur;

Joueur creerJoueur(const char *nom);

bool equipeKO(const Joueur *joueur);

void afficherEquipe(const Joueur *joueur);

#endif
