// TestsEvolution.h
// Tests de l'évolution de la grille sur plusieurs itérations (motifs dont on connaît le résultat).
#ifndef JDV_TESTS_TESTS_EVOLUTION_H
#define JDV_TESTS_TESTS_EVOLUTION_H

#include <string>
#include <vector>

#include "SuiteDeTests.h"

namespace jdv::tests {

/// Vérifie la grille après n itérations sur des motifs dont le résultat est connu.
class TestsEvolution : public SuiteDeTests {
public:
    /// Donne son titre à la suite.
    TestsEvolution();

protected:
    void executer() override;

private:
    // Planeur dans une grille 6 x 6, utilisé par plusieurs tests.
    static const std::vector<std::string> PLANEUR;

    void testerBloc();
    void testerClignotant();
    void testerPlaneur();
    void testerGrilleTorique();
    void testerObstacles();
    void testerMotifs();
    void testerFin();
};

}  // namespace jdv::tests

#endif
