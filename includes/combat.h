#ifndef COMBAT_H
#define COMBAT_H
#include "interface.h"
#include "pokemon.h"


typedef struct {
    EtatCombat etat;
    Sprite attaquant;
    Sprite cible;
    Texture2D repos;
    Texture2D reposCible;
    Texture2D course;
    Texture2D attaque;
    Texture2D degats;

    float vitesse;
    float xArret;

    Pokemon *pokemonAttaquant;
    Pokemon *pokemonCible;
    bool degatsAppliques;
} Combat;

Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D course, Texture2D attaque,Texture2D degats, Pokemon *pokemonAttaquant, Pokemon *pokemonCible);
void mettreAJourCombat(Combat *combat, float deltaTime);
void afficherEffetImpact(const Combat *combat,Texture2D texture);

#endif