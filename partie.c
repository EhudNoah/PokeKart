#include <stdio.h>
#include <stdlib.h>
#include "partie.h"

int lireEntier(const char *invite, int min, int max)
{
    char ligne[32];
    int valeur;

    while (1) {
        printf("%s", invite);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            printf("\nFin de l'entree, arret du jeu.\n");
            exit(0);
        }

        if (sscanf(ligne, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            return valeur;
        }

        printf("Entree invalide : tape un nombre entre %d et %d.\n", min, max);
    }
}

Pokemon *choisirPokemon(Joueur *joueur, const char *invite)
{
    while (1) {
        int choix = lireEntier(invite, 1, TAILLE_EQUIPE);
        Pokemon *p = &joueur->equipe[choix - 1];

        if (estKO(p)) {
            printf("%s est deja KO, choisis-en un autre.\n", p->nom);
        } else {
            return p;
        }
    }
}

void jouerTour(Joueur *courant, Joueur *adverse)
{
    printf("\n========== Tour de %s ==========\n", courant->nom);

    afficherEquipe(courant);
    afficherEquipe(adverse);

    Pokemon *attaquant = choisirPokemon(courant, "\nQuel Pokemon attaque ? (1-3) : ");
    Pokemon *cible = choisirPokemon(adverse, "Quel Pokemon adverse cibler ? (1-3) : ");

    int degats = calculerDegats(*attaquant, *cible);
    attaquer(attaquant, cible);

    printf("\n%s attaque %s : -%d PV\n", attaquant->nom, cible->nom, degats);

    if (estKO(cible)) {
        printf("%s est KO !\n", cible->nom);
    }
}

void jouerPartie(Joueur *joueur1, Joueur *joueur2)
{
    Joueur *courant = joueur1;
    Joueur *adverse = joueur2;

    while (1) {
        jouerTour(courant, adverse);

        if (equipeKO(adverse)) {
            printf("\n*** %s gagne la partie ! ***\n", courant->nom);
            return;
        }

        Joueur *temp = courant;
        courant = adverse;
        adverse = temp;
    }
}
