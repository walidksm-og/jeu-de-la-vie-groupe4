// FichierGrille.h
// Couche données : lecture et écriture des grilles dans des fichiers texte.
//
// Format (celui de l'énoncé) : la première ligne donne « lignes colonnes »,
// puis une ligne par rangée, avec les valeurs séparées par des espaces :
// 0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant.
#ifndef JDV_DONNEES_FICHIER_GRILLE_H
#define JDV_DONNEES_FICHIER_GRILLE_H

#include <iosfwd>
#include <memory>
#include <stdexcept>
#include <string>

#include "metier/Grille.h"

namespace jdv::donnees {

/// Erreur de lecture ou d'écriture d'un fichier (le message est destiné à l'utilisateur).
/// Elle hérite de std::runtime_error, l'exception standard pour les erreurs d'exécution.
class ErreurFichier : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;  // mêmes constructeurs que std::runtime_error
};

/// Classe utilitaire : elle n'a que des méthodes de classe (static), on ne crée jamais d'objet.
class FichierGrille {
public:
    FichierGrille() = delete;  // interdit de créer un objet FichierGrille

    /// Lit un fichier ; crée une GrilleTorique si torique est vrai. Lève ErreurFichier.
    static std::unique_ptr<metier::Grille> charger(const std::string& chemin, bool torique = false);
    /// Lit une grille depuis n'importe quel flux (fichier, texte...). Lève ErreurFichier.
    static std::unique_ptr<metier::Grille> lire(std::istream& flux, bool torique = false);
    /// Écrit la grille dans un fichier, au même format. Lève ErreurFichier.
    static void sauvegarder(const metier::Grille& grille, const std::string& chemin);
    /// Écrit la grille dans un flux, au même format.
    static void ecrire(const metier::Grille& grille, std::ostream& flux);

private:
    static std::unique_ptr<metier::Grille> lireEntete(std::istream& flux, bool torique);
    static bool lireDimensions(std::istream& flux, int& lignes, int& colonnes);
    static void lireRangee(const std::string& texte, int ligne, metier::Grille& grille);
    static const metier::EtatCellule& lireEtat(std::istream& valeurs, int ligne, int colonne);
    static void verifierFin(std::istream& flux);
    static std::string position(int ligne, int colonne);
};

}  // namespace jdv::donnees

#endif
