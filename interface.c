#include "interface.h"

void afficherArene(Texture2D arene) {
    //représente la partie de l'image qu'on veut afficher (ici toute l'image) et aussi Rectangle est inclus dans raylib.h
    Rectangle source = { 0, 0, (float)arene.width, (float)arene.height };

    // représente la zone de l'écran où on veut afficher l'image (ici toute la fenêtre)
    Rectangle destination = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };

    Vector2 origin = { 0, 0 };

    //permet de redimensionner l'image pour qu'elle s'adapte à la taille de la fenêtre et de l'afficher à l'écran
    DrawTexturePro(arene, source, destination, origin, 0.0f, WHITE);
}

Sprite chargerSprite(const char *chemin, float centreX) {
    Sprite sprite = {0};

    sprite.texture = LoadTexture(chemin);

    if (!IsTextureValid(sprite.texture)) {
        return sprite;
    }

    float hauteurSprite = GetScreenHeight() * 0.38f;

    sprite.Echelle = hauteurSprite / sprite.texture.height;

    sprite.position.x = centreX - (sprite.texture.width * sprite.Echelle) / 2.0f;

    sprite.position.y = GetScreenHeight() - (sprite.texture.height * sprite.Echelle);

    sprite.positionInitiale = sprite.position;

    return sprite;

}

void afficherSprite(Sprite sprite) {
    if (!IsTextureValid(sprite.texture)) {
        return;
    }

    DrawTextureEx(sprite.texture, sprite.position, 0.0f, sprite.Echelle, WHITE);
}