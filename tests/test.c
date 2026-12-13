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

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(DARKBLUE);

        afficherArene(arene);

        EndDrawing();
    }

    UnloadTexture(arene);
    CloseWindow();

    return 0;
}