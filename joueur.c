#include <stdio.h>
#include "joueur.h"

Joueur creerJoueur(const char *nom)
{
    Joueur joueur = {0};

    snprintf(joueur.nom, sizeof(joueur.nom), "%s", nom);

    return joueur;
}

bool equipeKO(const Joueur *joueur)
{
    for (int i = 0; i < TAILLE_EQUIPE; i++) {
        if (!estKO(&joueur->equipe[i])) {
            return false;
        }
    }
    return true;
}

void afficherEquipe(const Joueur *joueur)
{
    printf("Equipe de %s :\n", joueur->nom);

    for (int i = 0; i < TAILLE_EQUIPE; i++) {
        const Pokemon *p = &joueur->equipe[i];

        printf("  %d. %-12s [%-6s] PV %d/%d%s\n",
               i + 1, p->nom, nomType(p->type), p->pv, p->pvMax,
               estKO(p) ? "  (KO)" : "");
    }
}
