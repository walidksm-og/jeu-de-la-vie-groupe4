#include "metier/Motif.h"

namespace jdv::metier {

Motif::Motif(std::string nom, std::vector<Position> cellules) : nom(nom), cellules(cellules) {}

const std::string& Motif::getNom() const {
    return nom;
}

const std::vector<Position>& Motif::getCellules() const {
    return cellules;
}

// Liste des motifs. Chaque {ligne, colonne} est une cellule vivante du motif.
// « static » : la liste est créée au premier appel, puis réutilisée.
const std::vector<Motif>& Motif::catalogue() {
    static const std::vector<Motif> motifs = {
        Motif("planeur", {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}),     // se déplace en diagonale
        Motif("clignotant", {{0, 0}, {0, 1}, {0, 2}}),                  // alterne horizontal / vertical
        Motif("bloc", {{0, 0}, {0, 1}, {1, 0}, {1, 1}}),                // carré 2 x 2 qui ne bouge pas
        Motif("vaisseau", {{0, 1}, {0, 4}, {1, 0}, {2, 0}, {2, 4}, {3, 0}, {3, 1}, {3, 2}, {3, 3}}),
    };
    return motifs;
}

}  // namespace jdv::metier
