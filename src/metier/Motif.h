// Motif.h
// Extension : formes connues du jeu de la vie (planeur, bloc...) qu'on pose
// sur la grille pendant la simulation, avec le clavier ou la souris.
#ifndef JDV_METIER_MOTIF_H
#define JDV_METIER_MOTIF_H

#include <string>
#include <vector>

namespace jdv::metier {

/// Position d'une case, comptée à partir du coin haut-gauche du motif.
struct Position {
    int ligne;
    int colonne;
};

/// Motif connu du jeu de la vie, décrit par la liste de ses cellules vivantes.
class Motif {
public:
    /// Crée un motif avec son nom et ses cellules vivantes.
    Motif(std::string nom, std::vector<Position> cellules);

    /// Nom du motif (affiché dans le titre de la fenêtre).
    const std::string& getNom() const;
    /// Positions des cellules vivantes, à partir du coin haut-gauche du motif.
    const std::vector<Position>& getCellules() const;

    /// Liste de tous les motifs disponibles (créée une seule fois).
    static const std::vector<Motif>& catalogue();

private:
    std::string nom;
    std::vector<Position> cellules;
};

}  // namespace jdv::metier

#endif
