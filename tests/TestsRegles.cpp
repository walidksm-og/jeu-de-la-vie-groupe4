#include "TestsRegles.h"

#include <stdexcept>

#include "metier/EtatCellule.h"
#include "metier/Regle.h"

namespace jdv::tests {

using namespace jdv::metier;

TestsRegles::TestsRegles() : SuiteDeTests("Règle, états et voisinage") {}

void TestsRegles::executer() {
    testerRegleConway();
    testerEtats();
    testerVoisinage();
    testerConstructions();
}

// La règle de l'énoncé : naissance avec 3 voisines, survie avec 2 ou 3.
void TestsRegles::testerRegleConway() {
    const RegleConway regle;
    verifier(regle.naissance(3) && !regle.naissance(2) && !regle.naissance(4),
             "Conway : une cellule morte naît avec exactement 3 voisines");
    verifier(regle.survie(2) && regle.survie(3) && !regle.survie(1) && !regle.survie(4),
             "Conway : une cellule vivante survit avec 2 ou 3 voisines, sinon elle meurt");
}

// suivant() est la méthode polymorphe : l'état mort avec 3 voisines doit donner l'état vivant.
// On compare les adresses (&), car chaque état n'existe qu'une fois.
void TestsRegles::testerEtats() {
    const RegleConway regle;
    verifier(&EtatMort::instance().suivant(regle, 3) == &EtatVivant::instance(),
             "État mort + 3 voisines -> état vivant");
}

// Grille 3 x 3 pleine sauf le centre : le centre a 8 voisines vivantes.
// Sur un tore, le coin (0, 0) a aussi 8 voisines (dont 7 vivantes ici), prises de l'autre côté.
// « auto » laisse le compilateur trouver le type (ici std::unique_ptr<Grille>).
void TestsRegles::testerVoisinage() {
    const auto plein = grille({"1 1 1", "1 0 1", "1 1 1"});
    verifier(plein->compterVoisinesVivantes(1, 1) == 8, "Une cellule au centre a 8 voisines vivantes");
    const auto tore = grille({"1 1 1", "1 0 1", "1 1 1"}, true);
    verifier(tore->compterVoisinesVivantes(0, 0) == 7, "Sur un tore, un coin a des voisines de l'autre côté");
}

// Créer un jeu sans grille (nullptr) doit lever une exception.
void TestsRegles::testerConstructions() {
    bool refuse = false;
    try {
        Jeu invalide(nullptr, std::make_unique<RegleConway>());
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "Un jeu sans grille est refusé (exception)");
}

}  // namespace jdv::tests
