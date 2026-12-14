#include "combat.h"


Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D course, Texture2D attaque, Pokemon *pokemonAttaquant, Pokemon *pokemonCible ) {
    Combat combat = {0};

    combat.etat = CHOIX_CARTE;
    combat.attaquant = attaquant;
    combat.cible = cible;
    combat.repos = attaquant.texture;
    combat.course = course;
    combat.attaque = attaque;
    combat.vitesse = GetScreenWidth() * 0.25f;
    const float largeurjusquauBord = 277.0f * attaquant.Echelle;
    const float ecart = -40.0f;
    combat.xArret = cible.position.x - largeurjusquauBord - ecart;
    combat.pokemonAttaquant = pokemonAttaquant;
    combat.pokemonCible = pokemonCible;
    return combat;
}

void mettreAJourCombat(Combat *combat, float deltaTime) {
    bool cycleTermine = animerSprite(&combat->attaquant, deltaTime);
    animerSprite(&combat->cible, deltaTime);

    if (combat->etat == CHOIX_CARTE && IsKeyPressed(KEY_SPACE)) {
        combat -> etat = AVANCEMENT;
        changerAnimation(&combat->attaquant, combat->course, 10, 0.1f);
    }

    else if (combat->etat == AVANCEMENT) {
        combat->attaquant.position.x += combat->vitesse * deltaTime;
        if (combat->attaquant.position.x >= combat->xArret) {
            combat->attaquant.position.x = combat->xArret;
            combat->etat = ATTAQUE;
            combat->degatsAppliques = false;
            changerAnimation(&combat->attaquant, combat->attaque, 8, 0.1f);
        }
    }
    else if (combat->etat == ATTAQUE) {
        int image = combat->attaquant.ImageActuelle;
        if (image == 4 || image == 5) {
            if (!combat->degatsAppliques) {

            attaquer(combat->pokemonAttaquant, combat->pokemonCible);

            combat->degatsAppliques = true;
            }
        combat->cible.position.x = combat->cible.positionInitiale.x + 5.0f;
        combat->cible.couleur = RED;

        } else {

        combat->cible.position.x = combat->cible.positionInitiale.x;
        combat->cible.couleur = WHITE;
        }

        if (cycleTermine) {
            combat -> attaquant.versGauche = true;
            changerAnimation(&combat->attaquant, combat->course, 10, 0.1f);
            combat->etat = RETOUR;
        }
    }
    else if (combat->etat == RETOUR) {
        combat->attaquant.position.x -= combat->vitesse * deltaTime;
        if (combat->attaquant.position.x <= combat->attaquant.positionInitiale.x) {
            combat-> attaquant.position.x = combat->attaquant.positionInitiale.x;
            combat->attaquant.versGauche = false;
            changerAnimation(&combat->attaquant,combat->repos, 12, 0.1f);
            combat->etat = CHOIX_CARTE;
        }
    }

}