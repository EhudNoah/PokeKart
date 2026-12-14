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

    Sprite humain1 = chargerSprite("assets/planches/aventurier/repos.png",GetScreenWidth() * 0.25f, 12);
    Sprite creature1 = chargerSprite("assets/sprites/creatures/01_dos.png",GetScreenWidth() * 0.75f, 1);  

    EtatCombat etatCombat = CHOIX_CARTE;



    while (!WindowShouldClose())
    {

        float deltaTime = GetFrameTime();

        if (etatCombat == CHOIX_CARTE && IsKeyPressed(KEY_SPACE)) {
            etatCombat = AVANCEMENT;
        }


        animerSprite(&humain1, deltaTime);
        animerSprite(&creature1, deltaTime);


        BeginDrawing();

        ClearBackground(DARKBLUE);

        afficherArene(arene);

        afficherSprite(humain1);
        afficherSprite(creature1);

        DrawRectangle(10, 10, 500, 30, Fade(BLACK, 0.5f));

        if (etatCombat == CHOIX_CARTE) {
            DrawText("Choisissez une carte [ESPACE]", 20, 15, 20, WHITE);
        } else if (etatCombat == AVANCEMENT) {
            DrawText("Avancement", 20, 15, 20, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(humain1.texture);
    UnloadTexture(creature1.texture);
    UnloadTexture(arene);
    CloseWindow();

    return 0;
}