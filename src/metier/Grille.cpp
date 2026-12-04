#include "metier/Grille.h"

#include <stdexcept>

#include "metier/Motif.h"
#include "metier/Regle.h"

namespace jdv::metier {

// Crée la grille et toutes ses cellules (mortes au départ).
Grille::Grille(int lignes, int colonnes) : lignes(lignes), colonnes(colonnes) {
    if (!dimensionValide(lignes) || !dimensionValide(colonnes)) {
        throw std::invalid_argument("Taille de grille invalide");
    }
    // Le tableau contient lignes x colonnes cellules, créées avec Cellule() donc mortes.
    cellules.resize(lignes * colonnes);
}

int Grille::getLignes() const { return lignes; }

int Grille::getColonnes() const { return colonnes; }

// Renvoie la cellule demandée, après avoir vérifié qu'elle est bien dans la grille.
Cellule& Grille::cellule(int ligne, int colonne) {
    if (!contient(ligne, colonne)) {
        throw std::out_of_range("Cellule hors de la grille");
    }
    return cellules[indice(ligne, colonne)];
}

// Même méthode, mais pour une grille qu'on n'a pas le droit de modifier (const).
const Cellule& Grille::cellule(int ligne, int colonne) const {
    if (!contient(ligne, colonne)) {
        throw std::out_of_range("Cellule hors de la grille");
    }
    return cellules[indice(ligne, colonne)];
}

// Compte les voisines vivantes : on regarde les 9 cases du carré 3 x 3 autour de la cellule,
// sauf la case du centre (la cellule elle-même).
// dl et dc valent -1, 0 ou 1 : c'est le décalage en ligne et en colonne.
int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            bool estLeCentre = (dl == 0 && dc == 0);
            if (!estLeCentre && vivanteEn(ligne + dl, colonne + dc)) {
                total++;
            }
        }
    }
    return total;
}

// Compte toutes les cellules vivantes de la grille.
int Grille::compterVivantes() const {
    int total = 0;
    for (const Cellule& c : cellules) {
        if (c.estVivante()) { total++; }
    }
    return total;
}

// Calcule l'itération suivante en deux temps :
//  1) chaque cellule prépare son prochain état (personne ne change encore).
//     Les lignes sont découpées en bandes, et chaque bande est préparée par un thread ;
//  2) quand toutes les bandes sont finies, toutes les cellules changent en même temps.
// [this, &regle](int debut, int fin) { ... } est une lambda : une petite fonction écrite
// sur place, qui a le droit d'utiliser la grille (this) et la règle.
bool Grille::evoluer(const Regle& regle, const CalculParallele& calcul) {
    calcul.repartir(lignes, [this, &regle](int debut, int fin) { preparerLignes(regle, debut, fin); });
    bool change = false;  // devient vrai si au moins une cellule change
    for (Cellule& c : cellules) {
        if (c.appliquer()) { change = true; }
    }
    return change;
}

// Pose un motif (planeur, bloc...) : chaque case du motif devient vivante,
// sauf si c'est un obstacle (un obstacle ne change jamais).
void Grille::placerMotif(const Motif& motif, int ligne, int colonne) {
    for (const Position& position : motif.getCellules()) {
        int l = ligne + position.ligne;
        int c = colonne + position.colonne;
        if (normaliser(l, c) && !cellules[indice(l, c)].getEtat().estObstacle()) {
            cellules[indice(l, c)].setEtat(EtatVivant::instance());
        }
    }
}

bool Grille::estTorique() const { return false; }

// Deux grilles sont égales si elles ont la même taille et le même état dans chaque case.
// Les états sont uniques : on compare donc leurs adresses (&).
bool Grille::operator==(const Grille& autre) const {
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (std::size_t i = 0; i < cellules.size(); ++i) {
        if (&cellules[i].getEtat() != &autre.cellules[i].getEtat()) {
            return false;
        }
    }
    return true;
}

bool Grille::operator!=(const Grille& autre) const { return !(*this == autre); }

bool Grille::dimensionValide(int dimension) { return dimension >= 1 && dimension <= DIMENSION_MAX; }

// Bords fermés : une case hors de la grille n'existe pas, on renvoie donc faux.
bool Grille::normaliser(int& ligne, int& colonne) const {
    return contient(ligne, colonne);
}

bool Grille::contient(int ligne, int colonne) const {
    return ligne >= 0 && ligne < lignes && colonne >= 0 && colonne < colonnes;
}

// Les cellules sont rangées ligne après ligne dans un seul tableau.
// Exemple avec 10 colonnes : la case (2, 3) est à la position 2 x 10 + 3 = 23.
std::size_t Grille::indice(int ligne, int colonne) const {
    return ligne * colonnes + colonne;
}

// Prépare les cellules des lignes debut à fin - 1 (une bande). On peut le faire dans plusieurs
// threads en même temps sans risque : chaque thread lit les états actuels, que personne ne
// modifie pendant cette étape, et n'écrit que le prochain état des cellules de sa bande.
void Grille::preparerLignes(const Regle& regle, int debut, int fin) {
    for (int l = debut; l < fin; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            cellules[indice(l, c)].preparer(regle, compterVoisinesVivantes(l, c));
        }
    }
}

// Vrai si la case existe (après normaliser) et que sa cellule est vivante.
bool Grille::vivanteEn(int ligne, int colonne) const {
    return normaliser(ligne, colonne) && cellules[indice(ligne, colonne)].estVivante();
}

}  // namespace jdv::metier
