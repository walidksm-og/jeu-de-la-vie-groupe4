#include "TestsRegles.h"

#include <stdexcept>

#include "metier/EtatCellule.h"
#include "metier/Regle.h"

namespace jdv::tests {

using namespace jdv::metier;

TestsRegles::TestsRegles() : SuiteDeTests("Règles, états et voisinage") {}

void TestsRegles::executer() {
    testerRegleConway();
    testerRegleHighLife();
    testerEtats();
    testerVoisinage();
    testerNaissance();
    testerMort();
    testerConstructions();
}

// Les règles de l'énoncé : naissance avec 3 voisines, survie avec 2 ou 3.
void TestsRegles::testerRegleConway() {
    const RegleConway regle;
    verifier(regle.naissance(3) && !regle.naissance(2) && !regle.naissance(4),
             "Conway : une cellule morte naît avec exactement 3 voisines");
    verifier(regle.survie(2) && regle.survie(3), "Conway : une cellule vivante survit avec 2 ou 3 voisines");
    verifier(!regle.survie(1) && !regle.survie(4), "Conway : elle meurt avec moins de 2 ou plus de 3 voisines");
}

// HighLife : comme Conway, avec en plus une naissance à 6 voisines.
void TestsRegles::testerRegleHighLife() {
    const std::unique_ptr<Regle> regle = Regle::creer("highlife");
    verifier(regle->naissance(6) && regle->naissance(3), "HighLife : naissance avec 3 ou 6 voisines");
    verifier(regle->survie(2) && !regle->survie(6), "HighLife : survie avec 2 ou 3 voisines seulement");
}

// Chaque état donne le bon état suivant (on compare les adresses, car les états sont uniques).
void TestsRegles::testerEtats() {
    const RegleConway regle;
    verifier(&EtatMort::instance().suivant(regle, 3) == &EtatVivant::instance(), "État mort + 3 voisines -> vivant");
    verifier(&EtatVivant::instance().suivant(regle, 4) == &EtatMort::instance(), "État vivant + 4 voisines -> mort");
    verifier(&EtatObstacle::mort().suivant(regle, 3) == &EtatObstacle::mort(), "Un obstacle mort ne naît jamais");
    verifier(EtatCellule::depuisCode(3) == &EtatObstacle::vivant() && EtatCellule::depuisCode(4) == nullptr,
             "Conversion code de fichier -> état (0 à 3, sinon refus)");
}

// Grille 3 x 3 pleine sauf le centre : le centre a 8 voisines vivantes.
// « auto » laisse le compilateur trouver le type (ici std::unique_ptr<Grille>).
void TestsRegles::testerVoisinage() {
    const auto plein = grille({"1 1 1", "1 0 1", "1 1 1"});
    verifier(plein->compterVoisinesVivantes(1, 1) == 8, "Une cellule au centre a 8 voisines");
    verifier(plein->compterVoisinesVivantes(0, 0) == 2, "Un coin (bords fermés) n'a que 3 voisines, dont 2 vivantes");
    const auto tore = grille({"1 1 1", "1 0 1", "1 1 1"}, true);
    verifier(tore->compterVoisinesVivantes(0, 0) == 7, "Sur un tore, un coin a 8 voisines, dont 7 vivantes");
}

// La case du centre (1, 1) a 3 voisines vivantes : elle doit naître.
void TestsRegles::testerNaissance() {
    Jeu partie = jeu({"0 1 0", "1 0 1", "0 0 0"});
    partie.iterer();
    verifier(partie.getGrille().cellule(1, 1).estVivante(), "Une cellule morte avec 3 voisines devient vivante");
    verifier(!partie.getGrille().cellule(2, 1).estVivante(), "Une cellule morte avec 2 voisines reste morte");
}

// Une cellule seule meurt ; une cellule entourée de 4 voisines meurt aussi.
void TestsRegles::testerMort() {
    Jeu isolee = jeu({"0 0 0", "0 1 0", "0 0 0"});
    isolee.iterer();
    verifier(isolee.getGrille().compterVivantes() == 0, "Une cellule isolée meurt (moins de 2 voisines)");
    Jeu etouffee = jeu({"1 1 1", "1 1 0", "0 0 0"});
    etouffee.iterer();
    verifier(!etouffee.getGrille().cellule(1, 1).estVivante(), "Une cellule avec 4 voisines meurt (plus de 3)");
}

// Créer un jeu sans grille (nullptr) doit lever une exception.
void TestsRegles::testerConstructions() {
    bool refuse = false;
    try {
        Jeu invalide(nullptr, Regle::creer("conway"));
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse, "Un jeu sans grille est refusé (exception)");
}

}  // namespace jdv::tests
