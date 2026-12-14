#ifndef COMBAT_H
#define COMBAT_H
#include "interface.h"


typedef struct {
    EtatCombat etat;
    Sprite attaquant;
    Sprite cible;
    Texture2D repos;
    Texture2D course;
    Texture2D attaque;

    float vitesse;
    float xArret;
} Combat;

Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D course, Texture2D attaque);
void mettreAJourCombat(Combat *combat, float deltaTime);

#endif