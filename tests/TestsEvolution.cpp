#include "TestsEvolution.h"

#include "metier/Motif.h"

namespace jdv::tests {

using namespace jdv::metier;

// Le planeur dans le coin haut-gauche d'une grille 6 x 6 (une chaîne de texte par rangée).
const std::vector<std::string> TestsEvolution::PLANEUR = {"0 1 0 0 0 0", "0 0 1 0 0 0", "1 1 1 0 0 0",
                                                          "0 0 0 0 0 0", "0 0 0 0 0 0", "0 0 0 0 0 0"};

TestsEvolution::TestsEvolution() : SuiteDeTests("Évolution sur plusieurs itérations") {}

void TestsEvolution::executer() {
    testerBloc();
    testerClignotant();
    testerPlaneur();
    testerGrilleTorique();
    testerObstacles();
    testerMotifs();
    testerFin();
}

// Un carré 2 x 2 ne bouge jamais : dès la première itération, le jeu est stable.
void TestsEvolution::testerBloc() {
    Jeu partie = jeu({"0 0 0 0", "0 1 1 0", "0 1 1 0", "0 0 0 0"});
    verifier(!partie.iterer() && partie.estStable(), "Le bloc 2x2 est stable : l'automate n'évolue plus");
    verifier(partie.estTermine(100) && partie.getIteration() == 0, "Un automate stable est terminé");
}

// Trois cellules en ligne : verticales, puis horizontales, puis de nouveau verticales.
void TestsEvolution::testerClignotant() {
    const auto vertical = grille({"0 1 0", "0 1 0", "0 1 0"});
    const auto horizontal = grille({"0 0 0", "1 1 1", "0 0 0"});
    Jeu a = jeu({"0 1 0", "0 1 0", "0 1 0"});
    verifier(verifierGrille(a, *horizontal, 1), "Clignotant : vertical -> horizontal après 1 itération");
    Jeu b = jeu({"0 1 0", "0 1 0", "0 1 0"});
    verifier(verifierGrille(b, *vertical, 2), "Clignotant : retour à l'état initial après 2 itérations");
}

// Après 4 itérations, le planeur a la même forme, décalée d'une case vers le bas et la droite.
void TestsEvolution::testerPlaneur() {
    const auto attendu = grille({"0 0 0 0 0 0", "0 0 1 0 0 0", "0 0 0 1 0 0",
                                 "0 1 1 1 0 0", "0 0 0 0 0 0", "0 0 0 0 0 0"});
    Jeu partie = jeu(PLANEUR);
    verifier(verifierGrille(partie, *attendu, 4), "Planeur : décalé d'une case en diagonale après 4 itérations");
    verifier(partie.getIteration() == 4, "Le compteur d'itérations vaut 4");
}

// Sur un tore 6 x 6, le planeur fait le tour (6 cases x 4 itérations = 24) et revient au départ.
// Avec des bords fermés, il se bloque dans le coin et ne revient pas.
void TestsEvolution::testerGrilleTorique() {
    const auto depart = grille(PLANEUR, true);
    Jeu tore = jeu(PLANEUR, true);
    verifier(verifierGrille(tore, *depart, 24), "Tore 6x6 : le planeur revient à sa place après 24 itérations");
    Jeu ferme = jeu(PLANEUR);
    verifier(!verifierGrille(ferme, *depart, 24), "Bords fermés : le planeur ne revient pas (il se bloque)");
}

// 2 = obstacle mort, 3 = obstacle vivant : ils ne changent jamais, mais comptent comme voisines.
void TestsEvolution::testerObstacles() {
    Jeu partie = jeu({"1 1 0 0", "1 2 0 0", "0 0 0 3"});
    partie.iterer();
    verifier(partie.getGrille().cellule(1, 1).getEtat().code() == 2, "Un obstacle mort avec 3 voisines reste mort");
    verifier(partie.getGrille().cellule(2, 3).estVivante(), "Un obstacle vivant isolé reste vivant");
    Jeu voisins = jeu({"3 0 0", "3 0 0", "3 0 0"});
    voisins.iterer();
    verifier(voisins.getGrille().cellule(1, 1).estVivante(), "Les obstacles vivants comptent comme voisines");
}

// Poser un motif garde les obstacles ; sur un tore, un motif posé au bord passe de l'autre côté.
// catalogue()[0] = planeur, catalogue()[2] = bloc.
void TestsEvolution::testerMotifs() {
    Jeu partie = jeu({"0 0 0 0 0", "0 0 0 0 0", "0 0 2 0 0", "0 0 0 0 0", "0 0 0 0 0"});
    partie.placerMotif(Motif::catalogue()[0], 0, 0);
    verifier(partie.getGrille().compterVivantes() == 4, "Planeur posé : l'obstacle mort au centre est conservé");
    Jeu tore = jeu({"0 0 0 0", "0 0 0 0", "0 0 0 0", "0 0 0 0"}, true);
    tore.placerMotif(Motif::catalogue()[2], 3, 3);
    verifier(tore.getGrille().cellule(0, 0).estVivante(), "Sur un tore, un motif posé au bord passe de l'autre côté");
}

// Le clignotant ne s'arrête jamais tout seul : le jeu doit s'arrêter au nombre maximal (ici 3).
void TestsEvolution::testerFin() {
    Jeu partie = jeu({"0 1 0", "0 1 0", "0 1 0"});
    while (!partie.estTermine(3)) {
        partie.iterer();
    }
    verifier(partie.getIteration() == 3 && !partie.estStable(), "Un oscillateur s'arrête au nombre maximal d'itérations");
}

}  // namespace jdv::tests
