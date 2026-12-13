#include <stdio.h>
#include "pokemon.h"
#include "joueur.h"
#include "partie.h"
#include "config.h"

int main(void)
{
    Joueur j1 = creerJoueur("Jalal");
    j1.equipe[0] = creerPokemon("Carapuce", 50, 10, EAU);
    j1.equipe[1] = creerPokemon("Salameche", 60, 15, FEU);
    j1.equipe[2] = creerPokemon("Bulbizarre", 55, 12, PLANTE);

    Joueur j2 = creerJoueur("Ehud");
    j2.equipe[0] = creerPokemon("Tiplouf", 50, 10, EAU);
    j2.equipe[1] = creerPokemon("Ouisticram", 60, 15, FEU);
    j2.equipe[2] = creerPokemon("Tortipouss", 55, 12, PLANTE);

    jouerPartie(&j1, &j2);

    return 0;
}
