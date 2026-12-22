#include "interface.h"
#include <stdbool.h>

void afficherArene(Texture2D arene) {
    //représente la partie de l'image qu'on veut afficher (ici toute l'image) et aussi Rectangle est inclus dans raylib.h
    Rectangle source = { 0, 0, (float)arene.width, (float)arene.height };

    // représente la zone de l'écran où on veut afficher l'image (ici toute la fenêtre)
    Rectangle destination = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };

    Vector2 origin = { 0, 0 };

    //permet de redimensionner l'image pour qu'elle s'adapte à la taille de la fenêtre et de l'afficher à l'écran
    DrawTexturePro(arene, source, destination, origin, 0.0f, WHITE);
}

Sprite chargerSprite(const char *chemin, float centreX,int nombreImages) {
    Sprite sprite = {0};

    if (nombreImages <= 0) {
        return sprite;
    }

    sprite.texture = LoadTexture(chemin);
    sprite.couleur = WHITE; 
    sprite.versGauche = false;

    if (!IsTextureValid(sprite.texture)) {
        return sprite;
    }

    sprite.ImageActuelle = 0;
    sprite.nombreImages = nombreImages;
    sprite.tempsAnimation = 0.0f;
    sprite.dureeImage = 0.1f; // Durée d'affichage de chaque image en secondes

    float largeurImage = (float)sprite.texture.width / nombreImages;

    float hauteurSprite = GetScreenHeight() * 0.38f;

    float hauteurImage = (float)sprite.texture.height;
    if (nombreImages > 1 && sprite.texture.height == 225) {
        hauteurImage = 192.0f;
    }

    sprite.Echelle = hauteurSprite / hauteurImage;
    sprite.position.x = centreX - (largeurImage * sprite.Echelle) / 2.0f;

    sprite.position.y = GetScreenHeight() * 0.62f - hauteurSprite / 2.0f;

    sprite.positionInitiale = sprite.position;

    return sprite;

}

void afficherSprite(Sprite sprite) {
    if (!IsTextureValid(sprite.texture)) {
        return;
    }

    float largeurImage = (float)sprite.texture.width / sprite.nombreImages;
    float hauteurImage = (float)sprite.texture.height;

    Rectangle source = { largeurImage * sprite.ImageActuelle, 0, largeurImage, hauteurImage };
    if (sprite.versGauche) {
        source.width = -largeurImage; // Inverser la largeur pour retourner l'image horizontalement
    }

    Rectangle destination = { sprite.position.x, sprite.position.y, largeurImage * sprite.Echelle, hauteurImage * sprite.Echelle };

    Vector2 origin = { 0, 0 };

    DrawTexturePro(sprite.texture, source, destination, origin, 0.0f, sprite.couleur);


}

bool animerSprite(Sprite *sprite, float deltaTime) {
    if (sprite -> nombreImages <= 1 || sprite -> dureeImage <= 0.0f) {
        return false;
    }

    bool cycleTermine = false;
    sprite -> tempsAnimation += deltaTime;

    while (sprite -> tempsAnimation >= sprite -> dureeImage) {
        sprite -> tempsAnimation -= sprite -> dureeImage;
        sprite -> ImageActuelle++;

        if (sprite -> ImageActuelle >= sprite -> nombreImages) {
            sprite -> ImageActuelle = 0;
            cycleTermine = true;
        }
    }
    return cycleTermine;
}

void changerAnimation(Sprite *sprite, Texture2D texture, int nombreImages, float dureeImage) {
    if (!IsTextureValid(texture) || nombreImages <= 0 || dureeImage <= 0.0f) {
        return;
    }
    sprite->texture = texture;
    sprite->nombreImages = nombreImages;
    sprite->dureeImage = dureeImage;
    sprite->ImageActuelle = 0;
    sprite->tempsAnimation = 0.0f;

}

void afficherBarreVie(const Pokemon *pokemon, int x, int y) {
    int largeur = 300;
    int hauteur = 25;
    if (pokemon->pvMax <= 0) {
        return;
    }
    float proportion = (float)pokemon->pv / pokemon->pvMax;
    int largeurActuelle = largeur * proportion;

    Color couleur = GREEN;
    if (proportion <= 0.25f) {
        couleur = RED;
    }
    else if (proportion <= 0.50f) {
        couleur = YELLOW;
    }
    DrawRectangle(x-10,y-10, largeur + 20, 70, Fade(BLACK,0.7f));
    DrawText(pokemon->nom,x,y,20,WHITE);
    char *textePV = TextFormat("%d / %d PV", pokemon->pv, pokemon->pvMax);
    DrawText(textePV,x+largeur - MeasureText(textePV,20),y,20,WHITE);

    DrawRectangle(x,y + 25,largeur,hauteur,DARKGRAY);
    DrawRectangle(x,y + 25,largeurActuelle,hauteur,GREEN);
    DrawRectangleLines(x,y + 25,largeur,hauteur,BLACK);
}