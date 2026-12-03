// main_tests.cpp
// Programme de tests : lance toutes les suites et renvoie 0 si tous les tests sont réussis.
#include <iostream>
#include <memory>
#include <vector>

#include "TestsDonnees.h"
#include "TestsEvolution.h"
#include "TestsRegles.h"

using namespace jdv::tests;

// Affiche le message final, selon qu'il y a eu des échecs ou non.
void afficherBilan(int echecs) {
    if (echecs == 0) {
        std::cout << "\nTOUS LES TESTS SONT REUSSIS\n";
    } else {
        std::cout << "\nDES TESTS ONT ECHOUE\n";
    }
}

int main() {
    // Un tableau de suites de tests. Chaque case est un pointeur vers la classe mère SuiteDeTests.
    std::vector<std::unique_ptr<SuiteDeTests>> suites;
    suites.push_back(std::make_unique<TestsRegles>());
    suites.push_back(std::make_unique<TestsEvolution>());
    suites.push_back(std::make_unique<TestsDonnees>());
    int echecs = 0;
    for (const std::unique_ptr<SuiteDeTests>& suite : suites) {
        echecs += suite->lancer(std::cout);  // polymorphisme : chaque suite lance ses propres tests
    }
    afficherBilan(echecs);
    return echecs;  // 0 = tout est réussi
}
