#ifndef INTERFACE_H
#define INTERFACE_H
#include "raylib.h"

typedef struct {
    Texture2D texture;
    Vector2 position;
    Vector2 positionInitiale;
    float Echelle;
} Sprite;

void afficherArene(Texture2D arene);
Sprite chargerSprite(const char *chemin, float centreX);
void afficherSprite(Sprite sprite);

#endif