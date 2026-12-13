#include <stdio.h>
#include "pokemon.h"
#include "config.h"

int main(void)
{
    Pokemon carapuce = creerPokemon("Carapuce", 50, 10, EAU);

    Pokemon salameche = creerPokemon("Salameche", 60, 15, FEU);

    char *gagnant = combat(&carapuce, &salameche);

    printf("Le gagnant est : %s\n", gagnant);

    return 0;
}