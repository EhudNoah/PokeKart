#include "combat.h"
#include <stdbool.h>
#define DEBUT_IMPACT 4
#define NB_IMAGES_IMPACT 2


static bool impactEnCours(const Combat *combat) {
    int image = combat->attaquant.ImageActuelle;
    return combat->etat == ATTAQUE && image >= DEBUT_IMPACT && image < DEBUT_IMPACT + NB_IMAGES_IMPACT;

}

void afficherEffetImpact(const Combat *combat, Texture2D texture) {
    if (!impactEnCours(combat) ||!IsTextureValid(texture)) {
        return;
    }

    const Sprite *attaquant = &combat->attaquant;

    if (texture.height <= 0 ||
        texture.width <= 0 ||
        texture.width % texture.height != 0 || 
        attaquant->dureeImage <= 0
    ) {
        return;
    }

    Sprite effet = {0};

    effet.texture = texture;
    effet.couleur = WHITE;
    effet.nombreImages = texture.width / texture.height;

    int ImageLocale = attaquant->ImageActuelle - DEBUT_IMPACT;
    float fractionImage = attaquant -> tempsAnimation / attaquant -> dureeImage;
    float progression = (ImageLocale+fractionImage) / NB_IMAGES_IMPACT;

    effet.ImageActuelle = (int)(progression * effet.nombreImages);

    if (effet.ImageActuelle >= effet.nombreImages) {
        effet.ImageActuelle = effet.nombreImages - 1;
    }

    float taille = 192.0f * attaquant->Echelle;
    effet.Echelle = taille / texture.height;

    float centreX = attaquant->position.x + 260.0f * attaquant->Echelle;
    float centreY= attaquant->position.y + 175.0f * attaquant->Echelle;

    effet.position.x = centreX - taille / 2.0f;
    effet.position.y = centreY - taille / 2.0f;

    afficherSprite(effet);
}

Combat initialiserCombat(Sprite attaquant, Sprite cible, Texture2D course, Texture2D attaque,Texture2D degats, Pokemon *pokemonAttaquant, Pokemon *pokemonCible ) {
    Combat combat = {0};

    combat.etat = CHOIX_CARTE;
    combat.attaquant = attaquant;
    combat.cible = cible;
    combat.repos = attaquant.texture;
    combat.reposCible = cible.texture;
    combat.course = course;
    combat.attaque = attaque;
    combat.degats = degats;
    combat.vitesse = GetScreenWidth() * 0.25f;
    const float largeurjusquauBord = 277.0f * attaquant.Echelle;
    const float ecart = -150.0f;
    combat.xArret = cible.position.x - largeurjusquauBord - ecart;
    combat.pokemonAttaquant = pokemonAttaquant;
    combat.pokemonCible = pokemonCible;
    return combat;
}

void mettreAJourCombat(Combat *combat, float deltaTime) {
    bool cycleTermine = animerSprite(&combat->attaquant, deltaTime);
    bool cycleCibleTermine = animerSprite(&combat->cible, deltaTime);

    if (cycleCibleTermine && combat->cible.texture.id == combat->degats.id) {
        changerAnimation(&combat->cible, combat->reposCible, 12, 0.1f);
    }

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
        if (impactEnCours(combat)) {
            if (!combat->degatsAppliques) {
            attaquer(combat->pokemonAttaquant, combat->pokemonCible);
            changerAnimation(&combat->cible,combat->degats,6,0.1f);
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