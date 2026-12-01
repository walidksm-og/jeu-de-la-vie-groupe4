#include "metier/Regle.h"

#include <stdexcept>

namespace jdv::metier {

// Crée la bonne règle à partir de son nom (écrit par l'utilisateur avec --regle).
// std::make_unique crée l'objet ; le std::unique_ptr le détruira tout seul à la fin.
std::unique_ptr<Regle> Regle::creer(const std::string& nom) {
    if (nom == "conway") {
        return std::make_unique<RegleConway>();
    }
    if (nom == "highlife") {
        return std::make_unique<RegleHighLife>();
    }
    // Nom inconnu : on lève une exception, le programme affichera ce message.
    throw std::invalid_argument("Règle inconnue : " + nom + " (conway ou highlife attendu)");
}

// ===== RegleConway =====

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

// ===== RegleHighLife =====

// Comme Conway, mais une cellule morte naît aussi avec 6 voisines.
bool RegleHighLife::naissance(int voisinesVivantes) const {
    return voisinesVivantes == 3 || voisinesVivantes == 6;
}

bool RegleHighLife::survie(int voisinesVivantes) const {
    return voisinesVivantes == 2 || voisinesVivantes == 3;
}

std::string RegleHighLife::nom() const {
    return "HighLife B36/S23";
}

}  // namespace jdv::metier
