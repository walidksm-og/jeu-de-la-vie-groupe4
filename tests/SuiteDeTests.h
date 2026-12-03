// SuiteDeTests.h
// Base commune de tous les tests unitaires (écrits à la main, sans bibliothèque externe).
#ifndef JDV_TESTS_SUITE_DE_TESTS_H
#define JDV_TESTS_SUITE_DE_TESTS_H

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "metier/Grille.h"
#include "metier/Jeu.h"

namespace jdv::tests {

/// Suite de tests abstraite : chaque classe fille écrit ses tests dans executer().
class SuiteDeTests {
public:
    /// nom = titre de la suite, affiché avant ses résultats.
    explicit SuiteDeTests(std::string nom);
    virtual ~SuiteDeTests() = default;

    /// Lance la suite, affiche un bilan et renvoie le nombre d'échecs.
    int lancer(std::ostream& sortie);

    /// Fonction demandée par l'énoncé : fait avancer le jeu de `iterations` itérations,
    /// puis vérifie que la grille obtenue est exactement la grille attendue.
    static bool verifierGrille(metier::Jeu& jeu, const metier::Grille& attendue, int iterations);
    /// Construit une grille à partir de rangées écrites comme dans un fichier, ex. {"0 1 0", "0 1 0"}.
    static std::unique_ptr<metier::Grille> grille(const std::vector<std::string>& rangees,
                                                  bool torique = false);
    /// Construit un jeu (règle de Conway) à partir de rangées.
    static metier::Jeu jeu(const std::vector<std::string>& rangees, bool torique = false);

protected:
    // Note le résultat d'une vérification et l'affiche ([OK] ou [ECHEC]).
    void verifier(bool condition, const std::string& description);
    // Les tests de la suite (chaque classe fille écrit sa version).
    virtual void executer() = 0;

private:
    std::string nom;
    std::ostream* sortie;
    int reussis;
    int echoues;
};

}  // namespace jdv::tests

#endif
