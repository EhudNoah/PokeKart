#ifndef INTERFACE_H
#define INTERFACE_H
#include "raylib.h"
#include "pokemon.h"

typedef struct {
    Texture2D texture;
    Vector2 position;
    Vector2 positionInitiale;
    float Echelle;
    Color couleur; 
    bool versGauche;

    int ImageActuelle;
    int nombreImages;
    float tempsAnimation;
    float dureeImage;
} Sprite;

typedef enum {
    CHOIX_CARTE,
    AVANCEMENT,
    ATTAQUE,
    REACTION,
    RETOUR,
} EtatCombat;

void afficherArene(Texture2D arene);
Sprite chargerSprite(const char *chemin, float centreX, int nombreImages);
void afficherSprite(Sprite sprite);
bool animerSprite(Sprite *sprite, float deltaTime);
void changerAnimation(Sprite *sprite, Texture2D texture, int nombreImages, float dureeImage);
void afficherBarreVie(const Pokemon *pokemon, int x, int y);

#endif