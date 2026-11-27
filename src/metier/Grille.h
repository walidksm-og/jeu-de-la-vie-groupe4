/**
 * @file Grille.h
 * @brief Grille rectangulaire de cellules, à bords fermés.
 */
#ifndef JDV_METIER_GRILLE_H
#define JDV_METIER_GRILLE_H

#include <cstddef>
#include <vector>

#include "metier/Cellule.h"

namespace jdv::metier {

class Regle;

/// Grille de cellules. Bords fermés : hors de la grille, aucune cellule n'est vivante.
class Grille {
public:
    /// Dimension maximale acceptée (protège contre les fichiers aberrants).
    static constexpr int DIMENSION_MAX = 1000;

    /// Crée une grille de cellules mortes ; lève std::invalid_argument si la taille est invalide.
    Grille(int lignes, int colonnes);
    virtual ~Grille() = default;

    int getLignes() const;
    int getColonnes() const;
    /// Accès à une cellule ; lève std::out_of_range hors de la grille.
    Cellule& cellule(int ligne, int colonne);
    const Cellule& cellule(int ligne, int colonne) const;

    /// Nombre de voisines vivantes parmi les 8 cellules adjacentes.
    int compterVoisinesVivantes(int ligne, int colonne) const;
    /// Nombre total de cellules vivantes.
    int compterVivantes() const;
    /// Passe à l'itération suivante ; renvoie vrai si au moins une cellule a changé.
    bool evoluer(const Regle& regle);
    /// Vrai pour une grille torique (bords reliés).
    virtual bool estTorique() const;

    /// Deux grilles sont égales si elles ont la même taille et les mêmes états.
    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const;

    static bool dimensionValide(int dimension);

protected:
    /// Ramène (ligne, colonne) dans la grille si possible ; renvoie faux si la case n'existe pas.
    virtual bool normaliser(int& ligne, int& colonne) const;
    bool contient(int ligne, int colonne) const;

private:
    int lignes;
    int colonnes;
    std::vector<Cellule> cellules;  ///< stockage contigu, ligne par ligne

    std::size_t indice(int ligne, int colonne) const;
    bool vivanteEn(int ligne, int colonne) const;
};

}  // namespace jdv::metier

#endif
