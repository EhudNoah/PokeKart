#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int largeur;
    int hauteur;
    char titre[50];
    int fps;
    int pleinEcran;
    int volume;
} Config;

void chargerConfig(Config *config, const char *nomFichier);

#endif