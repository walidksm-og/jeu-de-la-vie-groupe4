// Grille.h
// La grille du jeu : des cellules rangées en lignes et en colonnes.
// Ici les bords sont fermés : en dehors de la grille, aucune cellule n'est vivante.
#ifndef JDV_METIER_GRILLE_H
#define JDV_METIER_GRILLE_H

#include <cstddef>
#include <vector>

#include "metier/CalculParallele.h"
#include "metier/Cellule.h"

namespace jdv::metier {

class Motif;
class Regle;

/// Grille rectangulaire de cellules, à bords fermés.
class Grille {
public:
    /// Taille maximale acceptée pour une dimension (protège contre les fichiers aberrants).
    static constexpr int DIMENSION_MAX = 1000;

    /// Crée une grille de cellules mortes ; lève std::invalid_argument si la taille est invalide.
    Grille(int lignes, int colonnes);
    virtual ~Grille() = default;

    /// Nombre de lignes de la grille.
    int getLignes() const;
    /// Nombre de colonnes de la grille.
    int getColonnes() const;
    /// Accès à une cellule ; lève std::out_of_range si la case est hors de la grille.
    Cellule& cellule(int ligne, int colonne);
    /// Même chose, pour une grille constante (lecture seule).
    const Cellule& cellule(int ligne, int colonne) const;

    /// Nombre de voisines vivantes parmi les 8 cases autour de la cellule.
    int compterVoisinesVivantes(int ligne, int colonne) const;
    /// Nombre total de cellules vivantes dans la grille.
    int compterVivantes() const;
    /// Passe à l'itération suivante, en répartissant le calcul sur les threads de « calcul »
    /// (un seul thread par défaut) ; renvoie vrai si au moins une cellule a changé.
    bool evoluer(const Regle& regle, const CalculParallele& calcul = CalculParallele());
    /// Pose un motif dont le coin haut-gauche est (ligne, colonne) ; les obstacles sont gardés.
    void placerMotif(const Motif& motif, int ligne, int colonne);
    /// Vrai pour une grille torique (bords reliés), faux ici.
    virtual bool estTorique() const;

    /// Deux grilles sont égales si elles ont la même taille et les mêmes états.
    bool operator==(const Grille& autre) const;
    /// Contraire de ==.
    bool operator!=(const Grille& autre) const;

    /// Vrai si la dimension est entre 1 et DIMENSION_MAX.
    static bool dimensionValide(int dimension);

protected:
    // Ramène (ligne, colonne) dans la grille si c'est possible ; renvoie faux si la case
    // n'existe pas. « virtual » : la grille torique remplace cette méthode par la sienne.
    virtual bool normaliser(int& ligne, int& colonne) const;
    bool contient(int ligne, int colonne) const;

private:
    int lignes;
    int colonnes;
    std::vector<Cellule> cellules;  // toutes les cellules à la suite, ligne après ligne

    std::size_t indice(int ligne, int colonne) const;
    void preparerLignes(const Regle& regle, int debut, int fin);
    bool vivanteEn(int ligne, int colonne) const;
};

}  // namespace jdv::metier

#endif
