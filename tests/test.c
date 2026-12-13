#include "config.h"
#include <raylib.h>
#include "interface.h"
#include <stdio.h>

int main(void)
{
    Config config;

    chargerConfig(&config, "config.txt");

    InitWindow(config.largeur, config.hauteur, config.titre);
    SetTargetFPS(config.fps);

    Texture2D arene = LoadTexture("assets/background/arene.png");

    if (!IsTextureValid(arene)) {
        printf("Erreur lors du chargement de l'image de l'arène.\n");
        CloseWindow();
        return 1;
    }

    Sprite humain1 = chargerSprite("assets/sprites/humain1.png",GetScreenWidth() * 0.25f);
    Sprite humain2 = chargerSprite("assets/sprites/humain2.png",GetScreenWidth() * 0.75f);  

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(DARKBLUE);

        afficherArene(arene);

        afficherSprite(humain1);
        afficherSprite(humain2);

        EndDrawing();
    }

    UnloadTexture(humain1.texture);
    UnloadTexture(humain2.texture);
    UnloadTexture(arene);
    CloseWindow();

    return 0;
}