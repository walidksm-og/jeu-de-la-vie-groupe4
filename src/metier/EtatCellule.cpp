#include "metier/EtatCellule.h"

#include "metier/Regle.h"

namespace jdv::metier {

// ----- EtatCellule -----

const EtatCellule* EtatCellule::depuisCode(int code) {
    switch (code) {
        case 0: return &EtatMort::instance();
        case 1: return &EtatVivant::instance();
        default: return nullptr;
    }
}

// ----- EtatVivant -----

const EtatVivant& EtatVivant::instance() {
    static const EtatVivant unique;
    return unique;
}

bool EtatVivant::estVivante() const {
    return true;
}

const EtatCellule& EtatVivant::suivant(const Regle& regle, int voisinesVivantes) const {
    if (regle.survie(voisinesVivantes)) {
        return *this;
    }
    return EtatMort::instance();
}

int EtatVivant::code() const {
    return 1;
}

// ----- EtatMort -----

const EtatMort& EtatMort::instance() {
    static const EtatMort unique;
    return unique;
}

bool EtatMort::estVivante() const {
    return false;
}

const EtatCellule& EtatMort::suivant(const Regle& regle, int voisinesVivantes) const {
    if (regle.naissance(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    return *this;
}

int EtatMort::code() const {
    return 0;
}

}  // namespace jdv::metier
