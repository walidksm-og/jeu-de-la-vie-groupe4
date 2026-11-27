#include "metier/Grille.h"

#include <stdexcept>

#include "metier/Regle.h"

namespace jdv::metier {

Grille::Grille(int lignes, int colonnes) : lignes(lignes), colonnes(colonnes) {
    if (!dimensionValide(lignes) || !dimensionValide(colonnes)) {
        throw std::invalid_argument("Taille de grille invalide");
    }
    cellules.resize(static_cast<std::size_t>(lignes) * static_cast<std::size_t>(colonnes));
}

int Grille::getLignes() const {
    return lignes;
}

int Grille::getColonnes() const {
    return colonnes;
}

Cellule& Grille::cellule(int ligne, int colonne) {
    if (!contient(ligne, colonne)) {
        throw std::out_of_range("Cellule hors de la grille");
    }
    return cellules[indice(ligne, colonne)];
}

const Cellule& Grille::cellule(int ligne, int colonne) const {
    if (!contient(ligne, colonne)) {
        throw std::out_of_range("Cellule hors de la grille");
    }
    return cellules[indice(ligne, colonne)];
}

int Grille::compterVoisinesVivantes(int ligne, int colonne) const {
    int total = 0;
    for (int dl = -1; dl <= 1; ++dl) {
        for (int dc = -1; dc <= 1; ++dc) {
            if ((dl != 0 || dc != 0) && vivanteEn(ligne + dl, colonne + dc)) {
                ++total;
            }
        }
    }
    return total;
}

int Grille::compterVivantes() const {
    int total = 0;
    for (const Cellule& c : cellules) {
        total += c.estVivante() ? 1 : 0;
    }
    return total;
}

bool Grille::evoluer(const Regle& regle) {
    for (int l = 0; l < lignes; ++l) {
        for (int c = 0; c < colonnes; ++c) {
            cellules[indice(l, c)].preparer(regle, compterVoisinesVivantes(l, c));
        }
    }
    bool change = false;
    for (Cellule& c : cellules) {
        change = c.appliquer() || change;
    }
    return change;
}

bool Grille::estTorique() const {
    return false;
}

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

bool Grille::operator!=(const Grille& autre) const {
    return !(*this == autre);
}

bool Grille::dimensionValide(int dimension) {
    return dimension >= 1 && dimension <= DIMENSION_MAX;
}

bool Grille::normaliser(int& ligne, int& colonne) const {
    return contient(ligne, colonne);  // bords fermés : rien n'existe hors de la grille
}

bool Grille::contient(int ligne, int colonne) const {
    return ligne >= 0 && ligne < lignes && colonne >= 0 && colonne < colonnes;
}

std::size_t Grille::indice(int ligne, int colonne) const {
    return static_cast<std::size_t>(ligne) * static_cast<std::size_t>(colonnes)
           + static_cast<std::size_t>(colonne);
}

bool Grille::vivanteEn(int ligne, int colonne) const {
    return normaliser(ligne, colonne) && cellules[indice(ligne, colonne)].estVivante();
}

}  // namespace jdv::metier
