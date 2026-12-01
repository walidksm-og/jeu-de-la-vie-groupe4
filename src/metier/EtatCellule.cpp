#include "metier/EtatCellule.h"

#include "metier/Regle.h"

namespace jdv::metier {

// ===== EtatCellule (classe mère) =====

// Par défaut, un état n'est pas un obstacle (seul EtatObstacle redéfinit cette méthode).
bool EtatCellule::estObstacle() const {
    return false;
}

// Transforme un chiffre lu dans le fichier en état.
// Le « & » devant renvoie l'adresse de l'objet (un pointeur).
const EtatCellule* EtatCellule::depuisCode(int code) {
    switch (code) {
        case 0: return &EtatMort::instance();
        case 1: return &EtatVivant::instance();
        case 2: return &EtatObstacle::mort();
        case 3: return &EtatObstacle::vivant();
        default: return nullptr;  // chiffre inconnu : celui qui appelle affichera une erreur
    }
}

// ===== EtatVivant =====

// Le mot « static » devant la variable : elle est créée une seule fois,
// au premier appel, puis gardée jusqu'à la fin du programme.
const EtatVivant& EtatVivant::instance() {
    static const EtatVivant unique;
    return unique;
}

bool EtatVivant::estVivante() const {
    return true;
}

// Une cellule vivante reste vivante si la règle dit qu'elle survit, sinon elle meurt.
const EtatCellule& EtatVivant::suivant(const Regle& regle, int voisinesVivantes) const {
    if (regle.survie(voisinesVivantes)) {
        return *this;  // *this = l'objet lui-même, donc l'état vivant
    }
    return EtatMort::instance();
}

int EtatVivant::code() const {
    return 1;
}

// ===== EtatMort =====

const EtatMort& EtatMort::instance() {
    static const EtatMort unique;
    return unique;
}

bool EtatMort::estVivante() const {
    return false;
}

// Une cellule morte devient vivante si la règle dit qu'elle naît, sinon elle reste morte.
const EtatCellule& EtatMort::suivant(const Regle& regle, int voisinesVivantes) const {
    if (regle.naissance(voisinesVivantes)) {
        return EtatVivant::instance();
    }
    return *this;
}

int EtatMort::code() const {
    return 0;
}

// ===== EtatObstacle =====

// On range le paramètre dans l'attribut grâce à la liste d'initialisation (après les « : »).
EtatObstacle::EtatObstacle(bool vivanteFixe) : vivanteFixe(vivanteFixe) {}

// Il existe deux obstacles : un vivant et un mort, créés une seule fois chacun.
const EtatObstacle& EtatObstacle::vivant() {
    static const EtatObstacle unique(true);
    return unique;
}

const EtatObstacle& EtatObstacle::mort() {
    static const EtatObstacle unique(false);
    return unique;
}

bool EtatObstacle::estVivante() const {
    return vivanteFixe;
}

bool EtatObstacle::estObstacle() const {
    return true;
}

// Les paramètres n'ont pas de nom : on ne s'en sert pas, la règle ne compte pas ici.
const EtatCellule& EtatObstacle::suivant(const Regle&, int) const {
    return *this;  // un obstacle ne change jamais d'état
}

int EtatObstacle::code() const {
    if (vivanteFixe) {
        return 3;  // obstacle vivant
    }
    return 2;  // obstacle mort
}

}  // namespace jdv::metier
