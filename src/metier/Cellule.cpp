#include "metier/Cellule.h"

namespace jdv::metier {

Cellule::Cellule() : Cellule(EtatMort::instance()) {}

Cellule::Cellule(const EtatCellule& etat) : etat(&etat), prochainEtat(&etat) {}

bool Cellule::estVivante() const {
    return etat->estVivante();
}

const EtatCellule& Cellule::getEtat() const {
    return *etat;
}

void Cellule::setEtat(const EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
    prochainEtat = &nouvelEtat;
}

void Cellule::preparer(const Regle& regle, int voisinesVivantes) {
    prochainEtat = &etat->suivant(regle, voisinesVivantes);  // polymorphisme d'héritage
}

bool Cellule::appliquer() {
    const bool change = (prochainEtat != etat);
    etat = prochainEtat;
    return change;
}

}  // namespace jdv::metier
