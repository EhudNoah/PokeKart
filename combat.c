#include "combat.h"


Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D course, Texture2D attaque) {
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
            changerAnimation(&combat->attaquant, combat->attaque, 8, 0.1f);
        }
    }
    else if (combat->etat == ATTAQUE && cycleTermine) {
        changerAnimation(&combat->attaquant, combat->repos, 12, 0.1f);
        combat->etat = REACTION;
    }
    else if (combat->etat == REACTION && IsKeyPressed(KEY_SPACE)) {
        combat->attaquant.position.x = combat->attaquant.positionInitiale.x;
        combat->etat = CHOIX_CARTE;
        changerAnimation(&combat->attaquant, combat->repos, 12, 0.1f);
    }

}