#include "config.h"
#include <stdio.h>
#include <string.h>


void chargerConfig(Config *config, const char *nomFichier) {
    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        config->largeur = 800;
        config->hauteur = 600;
        strcpy(config->titre, "Mon Application");
        config->fps = 60;
        config->pleinEcran = 0;
        config->volume = 50;
        return;
    }

    Config temp = {0};
    int resultat = fscanf(fichier,
        "largeur=%d\n"
        "hauteur=%d\n"
        "titre=%49[^\n]\n"
        "fps=%d\n"
        "pleinEcran=%d\n"
        "volume=%d\n",
        &temp.largeur,
        &temp.hauteur,
        temp.titre,
        &temp.fps,
        &temp.pleinEcran,
        &temp.volume
    );

    if (resultat == 6) {
        *config = temp;
    } else {
        config->largeur = 800;
        config->hauteur = 600;
        strcpy(config->titre, "Mon Application");
        config->fps = 60;
        config->pleinEcran = 0;
        config->volume = 50;
    }

    fclose(fichier);
}