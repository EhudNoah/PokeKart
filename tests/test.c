#include "config.h"
#include <raylib.h>
#include "interface.h"
#include <stdio.h>
#include "combat.h"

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
    Sprite creature1 = chargerSprite("assets/planches/slime/repos.png",GetScreenWidth() * 0.75f, 12); 
    Texture2D course = LoadTexture("assets/planches/aventurier/course.png"); 
    Texture2D attaque = LoadTexture("assets/planches/aventurier/attaque.png");
    Texture2D repos = humain1.texture;
    Texture2D effet = LoadTexture("assets/effets/plosions.png"); 
    Texture2D degats = LoadTexture("assets/planches/slime/degats.png");
    if (!IsTextureValid(effet)) {
        printf("Non valide");
    }


    Pokemon aventurier = creerPokemon("Aventurier",100,20,EAU);
    Pokemon crabe = creerPokemon("Crabe",100,10,EAU);

    Combat combat = initialiserCombat(humain1,creature1,course,attaque,degats,&aventurier,&crabe);


    while (!WindowShouldClose())
    {

        float deltaTime = GetFrameTime();
        mettreAJourCombat(&combat, deltaTime);
        BeginDrawing();
        ClearBackground(DARKBLUE);
        afficherArene(arene);
        afficherSprite(combat.attaquant);
        afficherSprite(combat.cible);
        afficherEffetImpact(&combat,effet);
        DrawRectangle(10, 10, 500, 30, Fade(BLACK, 0.5f));
        if (combat.etat == CHOIX_CARTE) {
            DrawText("Choisissez une carte [ESPACE]", 20, 15, 20, WHITE);
        } else if (combat.etat == AVANCEMENT) {
            DrawText("Avancement", 20, 15, 20, WHITE);
        }
        else if (combat.etat == ATTAQUE) {
            DrawText("Attaque", 20, 15, 20, WHITE);
        } else if (combat.etat == RETOUR) {
            DrawText("Attaque terminée [ESPACE]", 20, 15, 20, WHITE);
        }
        DrawText(TextFormat("PV du crabe: %d / %d", crabe.pv, crabe.pvMax),900,20,25,BLACK);
        EndDrawing();
    }

    UnloadTexture(repos);
    UnloadTexture(course);
    UnloadTexture(attaque);
    UnloadTexture(degats);
    if (IsTextureValid(effet)) {
        UnloadTexture(effet);
    }
    UnloadTexture(creature1.texture);
    UnloadTexture(arene);
    CloseWindow();

    return 0;
}