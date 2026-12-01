#include "metier/Jeu.h"

#include <stdexcept>
#include <utility>

namespace jdv::metier {

// Un std::unique_ptr ne peut pas être copié : std::move « déplace » la grille et la règle
// dans les attributs du jeu. C'est maintenant le jeu qui en est propriétaire.
Jeu::Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)), iteration(0), stable(false) {
    // this-> désigne l'attribut (et non le paramètre qui porte le même nom).
    if (this->grille == nullptr || this->regle == nullptr) {
        throw std::invalid_argument("Le jeu a besoin d'une grille et d'une règle");
    }
}

// Fait avancer le jeu d'une itération.
bool Jeu::iterer() {
    if (stable) {
        return false;  // plus rien ne bouge : inutile de recalculer
    }
    bool aChange = grille->evoluer(*regle);
    stable = !aChange;
    if (aChange) {
        iteration++;
    }
    return aChange;
}

// Le jeu s'arrête quand plus rien ne bouge ou quand on a fait le nombre maximal d'itérations.
bool Jeu::estTermine(int iterationsMax) const {
    return stable || iteration >= iterationsMax;
}

bool Jeu::estStable() const {
    return stable;
}

int Jeu::getIteration() const {
    return iteration;
}

const Grille& Jeu::getGrille() const {
    return *grille;
}

const Regle& Jeu::getRegle() const {
    return *regle;
}

// Après avoir posé un motif, la grille a changé : le jeu n'est plus stable.
void Jeu::placerMotif(const Motif& motif, int ligne, int colonne) {
    grille->placerMotif(motif, ligne, colonne);
    stable = false;
}

}  // namespace jdv::metier
