#include "SuiteDeTests.h"

#include <ostream>
#include <sstream>

#include "donnees/FichierGrille.h"

namespace jdv::tests {

SuiteDeTests::SuiteDeTests(std::string nom) : nom(nom), sortie(nullptr), reussis(0), echoues(0) {}

// Affiche le titre, lance les tests de la classe fille, puis affiche le bilan.
int SuiteDeTests::lancer(std::ostream& flux) {
    sortie = &flux;
    flux << "== " << nom << " ==\n";
    executer();  // méthode virtuelle : ce sont les tests de la classe fille qui sont lancés
    flux << "   " << reussis << " réussi(s), " << echoues << " échec(s)\n";
    return echoues;
}

// Fait avancer le jeu, puis compare la grille obtenue avec la grille attendue (opérateur ==).
bool SuiteDeTests::verifierGrille(metier::Jeu& jeu, const metier::Grille& attendue, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        jeu.iterer();
    }
    return jeu.getGrille() == attendue;
}

// Fabrique le texte d'un fichier de grille, puis le lit avec FichierGrille.
// Une rangée "0 1 0" fait 5 caractères pour 3 valeurs : colonnes = (5 + 1) / 2 = 3.
std::unique_ptr<metier::Grille> SuiteDeTests::grille(const std::vector<std::string>& rangees, bool torique) {
    std::size_t colonnes = 0;
    if (!rangees.empty()) {
        colonnes = (rangees[0].size() + 1) / 2;
    }
    std::string contenu = std::to_string(rangees.size()) + " " + std::to_string(colonnes) + "\n";
    for (const std::string& rangee : rangees) {
        contenu += rangee + "\n";
    }
    std::istringstream texte(contenu);
    return donnees::FichierGrille::lire(texte, torique);
}

metier::Jeu SuiteDeTests::jeu(const std::vector<std::string>& rangees, bool torique) {
    return metier::Jeu(grille(rangees, torique), std::make_unique<metier::RegleConway>());
}

// Compte le résultat et affiche une ligne [OK] ou [ECHEC].
void SuiteDeTests::verifier(bool condition, const std::string& description) {
    if (condition) {
        reussis++;
        *sortie << "  [OK]    " << description << '\n';
    } else {
        echoues++;
        *sortie << "  [ECHEC] " << description << '\n';
    }
}

}  // namespace jdv::tests
