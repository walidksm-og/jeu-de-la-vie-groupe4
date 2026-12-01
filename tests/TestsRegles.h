// TestsRegles.h
// Tests des règles, des états et du comptage des voisines.
#ifndef JDV_TESTS_TESTS_REGLES_H
#define JDV_TESTS_TESTS_REGLES_H

#include "SuiteDeTests.h"

namespace jdv::tests {

/// Vérifie les briques de base : règles de Conway et HighLife, états, voisinage, naissance et mort.
class TestsRegles : public SuiteDeTests {
public:
    /// Donne son titre à la suite.
    TestsRegles();

protected:
    void executer() override;

private:
    void testerRegleConway();
    void testerRegleHighLife();
    void testerEtats();
    void testerVoisinage();
    void testerNaissance();
    void testerMort();
    void testerConstructions();
};

}  // namespace jdv::tests

#endif
