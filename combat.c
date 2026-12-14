#include "combat.h"


Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D repos, Texture2D course, Texture2D attaque) {
    Combat combat = {0};

    combat.etat = CHOIX_CARTE;
    combat.attaquant = attaquant;
    combat.cible = cible;
    combat.repos = repos;
    combat.course = course;
    combat.attaque = attaque;
    combat.vitesse = GetScreenWidth() * 0.25f;
    const float largeurjusquauBord = 277.0f * attaquant.Echelle;
    const float ecart = -40.0f;
    combat.xArret = cible.position.x - largeurjusquauBord - ecart;
    return combat;
}

void mettreAJourCombat(Combat *combat, float deltaTime) {
    // Mettre à jour l'état du combat en fonction de l'état actuel et du temps écoulé

}