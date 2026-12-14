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
    Texture2D course = LoadTexture("assets/planches/aventurier/course.png"); 
    Texture attaque = LoadTexture("assets/planches/aventurier/attaque.png");
    Texture2D repos = humain1.texture; 

    EtatCombat etatCombat = CHOIX_CARTE;
    const float vitesse = GetScreenWidth() * 0.25f;
    const float largeurjusquauBord = 277.0f * humain1.Echelle;
    const float ecart = -40.0f;
    float xArret = creature1.position.x - largeurjusquauBord - ecart;



    while (!WindowShouldClose())
    {

        float deltaTime = GetFrameTime();
        animerSprite(&creature1, deltaTime);
        bool cycleTermine = animerSprite(&humain1, deltaTime);

        

        if (etatCombat == CHOIX_CARTE && IsKeyPressed(KEY_SPACE)) {
            etatCombat = AVANCEMENT;
            changerAnimation(&humain1, course, 10, 0.1f); 
        } else if (etatCombat == AVANCEMENT) {
            humain1.position.x += vitesse * deltaTime;
            if (humain1.position.x >= xArret) {
                humain1.position.x = xArret;
                etatCombat = ATTAQUE;
                changerAnimation(&humain1, attaque, 8, 0.1f); 
            }
        }
        else if (etatCombat == ATTAQUE ) {
            if (cycleTermine) {
                changerAnimation(&humain1, repos, 12, 0.1f);
                etatCombat = REACTION;
            }
        }
            else if (etatCombat == REACTION && IsKeyPressed(KEY_SPACE)) {
                humain1.position.x = humain1.positionInitiale.x;
                etatCombat = CHOIX_CARTE;
                changerAnimation(&humain1, repos, 12, 0.1f);

    }
        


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
        else if (etatCombat == ATTAQUE) {
            DrawText("Attaque", 20, 15, 20, WHITE);
        } else if (etatCombat == REACTION) {
            DrawText("Attaque terminée [ESPACE]", 20, 15, 20, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(repos);
    UnloadTexture(course);
    UnloadTexture(attaque);
    UnloadTexture(creature1.texture);
    UnloadTexture(arene);
    CloseWindow();

    return 0;
}