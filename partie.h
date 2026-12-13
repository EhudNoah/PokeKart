#ifndef PARTIE_H
#define PARTIE_H

#include "joueur.h"

int lireEntier(const char *invite, int min, int max);

Pokemon *choisirPokemon(Joueur *joueur, const char *invite);

void jouerTour(Joueur *courant, Joueur *adverse);

void jouerPartie(Joueur *joueur1, Joueur *joueur2);

#endif
