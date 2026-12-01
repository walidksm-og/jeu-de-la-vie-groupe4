#include "metier/GrilleTorique.h"

namespace jdv::metier {

bool GrilleTorique::estTorique() const {
    return true;
}

// Seule différence avec Grille : au lieu de refuser une case hors de la grille,
// on la ramène de l'autre côté.
bool GrilleTorique::normaliser(int& ligne, int& colonne) const {
    ligne = ramener(ligne, getLignes());
    colonne = ramener(colonne, getColonnes());
    return true;  // sur un tore, toute position existe
}

// Ramène une position dans l'intervalle [0, taille - 1].
// Exemple avec taille = 10 : -1 devient 9, et 10 devient 0.
int GrilleTorique::ramener(int valeur, int taille) {
    while (valeur < 0) {
        valeur = valeur + taille;  // sorti par le haut ou la gauche : on revient par le bas ou la droite
    }
    while (valeur >= taille) {
        valeur = valeur - taille;  // sorti par le bas ou la droite : on revient par le haut ou la gauche
    }
    return valeur;
}

}  // namespace jdv::metier
