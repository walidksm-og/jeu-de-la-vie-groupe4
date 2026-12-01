#include "metier/Cellule.h"

namespace jdv::metier {

// Une cellule créée sans paramètre est morte : on appelle l'autre constructeur.
Cellule::Cellule() : Cellule(EtatMort::instance()) {}

// Au départ, l'état actuel et le prochain état sont les mêmes.
Cellule::Cellule(const EtatCellule& etat) : etat(&etat), prochainEtat(&etat) {}

bool Cellule::estVivante() const {
    return etat->estVivante();  // on demande à l'état (la flèche -> sert avec un pointeur)
}

const EtatCellule& Cellule::getEtat() const {
    return *etat;
}

void Cellule::setEtat(const EtatCellule& nouvelEtat) {
    etat = &nouvelEtat;
    prochainEtat = &nouvelEtat;
}

// Étape 1 : on calcule le prochain état et on le garde de côté.
// suivant() est virtuelle : c'est la version de l'état actuel (vivant, mort ou obstacle)
// qui est appelée. C'est le polymorphisme d'héritage.
void Cellule::preparer(const Regle& regle, int voisinesVivantes) {
    prochainEtat = &etat->suivant(regle, voisinesVivantes);
}

// Étape 2 : la cellule prend son nouvel état.
// Les états sont uniques, donc il suffit de comparer les adresses pour savoir s'il a changé.
bool Cellule::appliquer() {
    const bool change = (prochainEtat != etat);
    etat = prochainEtat;
    return change;
}

}  // namespace jdv::metier
