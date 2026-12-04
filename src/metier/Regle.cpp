#include "metier/Regle.h"

namespace jdv::metier {

// Une cellule morte naît avec exactement 3 voisines vivantes.
bool RegleConway::naissance(int voisinesVivantes) const {
    return voisinesVivantes == 3;
}

// Une cellule vivante survit avec 2 ou 3 voisines vivantes, sinon elle meurt.
bool RegleConway::survie(int voisinesVivantes) const {
    return voisinesVivantes == 2 || voisinesVivantes == 3;
}

std::string RegleConway::nom() const {
    return "Conway B3/S23";
}

}  // namespace jdv::metier
