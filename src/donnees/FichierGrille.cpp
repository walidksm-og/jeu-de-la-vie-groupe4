#include "donnees/FichierGrille.h"

#include <fstream>
#include <istream>
#include <ostream>
#include <sstream>

#include "metier/GrilleTorique.h"

namespace jdv::donnees {

// Permet d'écrire EtatCellule et Grille au lieu de metier::EtatCellule et metier::Grille.
using metier::EtatCellule;
using metier::Grille;

// Ouvre le fichier puis lit la grille qu'il contient.
std::unique_ptr<Grille> FichierGrille::charger(const std::string& chemin, bool torique) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'ouvrir le fichier « " + chemin + " »");
    }
    return lire(fichier, torique);
}

// Lit la première ligne (la taille), puis une ligne de texte par rangée de la grille.
std::unique_ptr<Grille> FichierGrille::lire(std::istream& flux, bool torique) {
    std::unique_ptr<Grille> grille = lireEntete(flux, torique);
    std::string texte;
    for (int l = 0; l < grille->getLignes(); ++l) {
        if (!std::getline(flux, texte)) {  // getline lit une ligne entière du fichier
            throw ErreurFichier("Rangée " + std::to_string(l + 1) + " manquante");
        }
        lireRangee(texte, l, *grille);
    }
    verifierFin(flux);  // il ne doit rien rester après la dernière rangée
    return grille;
}

// Ouvre (ou crée) le fichier en écriture, puis y écrit la grille.
void FichierGrille::sauvegarder(const Grille& grille, const std::string& chemin) {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier("Impossible d'écrire le fichier « " + chemin + " »");
    }
    ecrire(grille, fichier);
}

// Écrit la taille, puis chaque rangée : les codes des cellules séparés par un espace.
void FichierGrille::ecrire(const Grille& grille, std::ostream& flux) {
    flux << grille.getLignes() << ' ' << grille.getColonnes() << '\n';
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            if (c > 0) {
                flux << ' ';  // un espace entre deux valeurs, pas avant la première
            }
            flux << grille.cellule(l, c).getEtat().code();
        }
        flux << '\n';  // fin de la rangée
    }
}

// Lit la taille sur la première ligne et crée une grille vide de cette taille.
std::unique_ptr<Grille> FichierGrille::lireEntete(std::istream& flux, bool torique) {
    int lignes = 0;
    int colonnes = 0;
    if (!lireDimensions(flux, lignes, colonnes)) {
        throw ErreurFichier("Ligne 1 : deux entiers entre 1 et " + std::to_string(Grille::DIMENSION_MAX)
                            + " attendus (nombre de lignes puis de colonnes)");
    }
    if (torique) {
        return std::make_unique<metier::GrilleTorique>(lignes, colonnes);
    }
    return std::make_unique<Grille>(lignes, colonnes);
}

// Renvoie vrai si la première ligne contient exactement deux nombres valides.
// istringstream permet de lire un texte comme on lirait un fichier, avec >>.
bool FichierGrille::lireDimensions(std::istream& flux, int& lignes, int& colonnes) {
    std::string texte;
    std::getline(flux, texte);
    std::istringstream entete(texte);
    std::string reste;
    if (!(entete >> lignes >> colonnes) || entete >> reste) {
        return false;  // il manque un nombre, ou il y a quelque chose en trop
    }
    return Grille::dimensionValide(lignes) && Grille::dimensionValide(colonnes);
}

// Lit une rangée : une valeur par colonne, et rien de plus.
void FichierGrille::lireRangee(const std::string& texte, int ligne, Grille& grille) {
    std::istringstream valeurs(texte);
    for (int c = 0; c < grille.getColonnes(); ++c) {
        grille.cellule(ligne, c).setEtat(lireEtat(valeurs, ligne, c));
    }
    std::string reste;
    if (valeurs >> reste) {
        throw ErreurFichier("Rangée " + std::to_string(ligne + 1) + " : trop de valeurs");
    }
}

// Lit une valeur et la transforme en état. Erreur si la valeur manque ou n'est pas 0, 1, 2 ou 3.
const EtatCellule& FichierGrille::lireEtat(std::istream& valeurs, int ligne, int colonne) {
    int code = -1;
    const EtatCellule* etat = nullptr;
    if (valeurs >> code) {
        etat = EtatCellule::depuisCode(code);  // reste nullptr si le code n'existe pas
    }
    if (etat == nullptr) {
        throw ErreurFichier(position(ligne, colonne) + " : valeur manquante ou invalide (0, 1, 2 ou 3 attendu)");
    }
    return *etat;
}

// Après la dernière rangée, le fichier ne doit plus rien contenir (sauf des espaces).
void FichierGrille::verifierFin(std::istream& flux) {
    std::string reste;
    if (flux >> reste) {
        throw ErreurFichier("Données en trop après la dernière rangée de la grille");
    }
}

// Texte « Rangée x, colonne y » pour les messages d'erreur (on compte à partir de 1).
std::string FichierGrille::position(int ligne, int colonne) {
    return "Rangée " + std::to_string(ligne + 1) + ", colonne " + std::to_string(colonne + 1);
}

}  // namespace jdv::donnees
