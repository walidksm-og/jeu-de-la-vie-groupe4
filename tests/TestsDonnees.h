// TestsDonnees.h
// Tests de la couche données : lecture, écriture et erreurs de fichier.
#ifndef JDV_TESTS_TESTS_DONNEES_H
#define JDV_TESTS_TESTS_DONNEES_H

#include <string>

#include "SuiteDeTests.h"

namespace jdv::tests {

/// Vérifie le format de fichier de l'énoncé et la robustesse face aux fichiers incorrects.
class TestsDonnees : public SuiteDeTests {
public:
    /// Donne son titre à la suite.
    TestsDonnees();

protected:
    void executer() override;

private:
    void testerLectureEnonce();
    void testerEcriture();
    void testerErreursEntete();
    void testerErreursCellules();
    void testerFichierAbsent();
    void testerSauvegarde();
    void testerFichiersReference();
    void testerDossierSortie();

    // Vrai si la lecture du texte lève bien une ErreurFichier.
    static bool estRefuse(const std::string& contenu);
    // Vérifie le fichier initial après n itérations contre le fichier attendu.
    bool comparerFichiers(const std::string& initial, const std::string& attendu, int iterations);
};

}  // namespace jdv::tests

#endif
