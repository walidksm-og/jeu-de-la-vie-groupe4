#include "metier/Jeu.h"

#include <stdexcept>
#include <utility>

namespace jdv::metier {

Jeu::Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle)
    : grille(std::move(grille)), regle(std::move(regle)), iteration(0), stable(false) {
    if (!this->grille || !this->regle) {
        throw std::invalid_argument("Le jeu a besoin d'une grille et d'une règle");
    }
}

bool Jeu::iterer() {
    if (stable) {
        return false;
    }
    stable = !grille->evoluer(*regle);
    if (!stable) {
        ++iteration;
    }
    return !stable;
}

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

}  // namespace jdv::metier
