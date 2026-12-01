// GrilleTorique.h
// Extension : une grille dont les bords opposés se touchent (comme un tore, un donut).
// Ce qui sort à droite revient à gauche, ce qui sort en bas revient en haut.
#ifndef JDV_METIER_GRILLE_TORIQUE_H
#define JDV_METIER_GRILLE_TORIQUE_H

#include "metier/Grille.h"

namespace jdv::metier {

/// Grille torique : la colonne 0 est voisine de la colonne N-1, et de même pour les lignes.
/// Elle peut remplacer une Grille partout (principe de substitution de Liskov) :
/// seule la façon de trouver les voisines change.
class GrilleTorique : public Grille {
public:
    using Grille::Grille;  // mêmes constructeurs que Grille
    bool estTorique() const override;

protected:
    bool normaliser(int& ligne, int& colonne) const override;

private:
    static int ramener(int valeur, int taille);
};

}  // namespace jdv::metier

#endif
