#include "metier/Regle.h"

#include <stdexcept>

namespace jdv::metier {

std::unique_ptr<Regle> Regle::creer(const std::string& nom) {
    if (nom == "conway") {
        return std::make_unique<RegleConway>();
    }
    throw std::invalid_argument("Règle inconnue : " + nom + " (conway attendu)");
}

// ----- RegleConway -----

bool RegleConway::naissance(int voisinesVivantes) const {
    return voisinesVivantes == 3;
}

bool RegleConway::survie(int voisinesVivantes) const {
    return voisinesVivantes == 2 || voisinesVivantes == 3;
}

std::string RegleConway::nom() const {
    return "Conway B3/S23";
}

}  // namespace jdv::metier
