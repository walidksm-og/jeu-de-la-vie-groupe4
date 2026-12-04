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
    testerParallele();
}

// Un carré 2 x 2 ne bouge jamais : dès la première itération, le jeu est stable et terminé.
void TestsEvolution::testerBloc() {
    Jeu partie = jeu({"0 0 0 0", "0 1 1 0", "0 1 1 0", "0 0 0 0"});
    verifier(!partie.iterer() && partie.estStable() && partie.estTermine(100),
             "Le bloc 2x2 ne bouge pas : l'automate est stable et s'arrête");
}

// Trois cellules en ligne : verticales, puis horizontales.
void TestsEvolution::testerClignotant() {
    const auto horizontal = grille({"0 0 0", "1 1 1", "0 0 0"});
    Jeu partie = jeu({"0 1 0", "0 1 0", "0 1 0"});
    verifier(verifierGrille(partie, *horizontal, 1), "Clignotant : vertical -> horizontal après 1 itération");
}

// Après 4 itérations, le planeur a la même forme, décalée d'une case vers le bas et la droite.
void TestsEvolution::testerPlaneur() {
    const auto attendu = grille({"0 0 0 0 0 0", "0 0 1 0 0 0", "0 0 0 1 0 0",
                                 "0 1 1 1 0 0", "0 0 0 0 0 0", "0 0 0 0 0 0"});
    Jeu partie = jeu(PLANEUR);
    verifier(verifierGrille(partie, *attendu, 4), "Planeur : décalé d'une case en diagonale après 4 itérations");
}

// Sur un tore 6 x 6, le planeur fait le tour (6 cases x 4 itérations = 24) et revient au départ.
void TestsEvolution::testerGrilleTorique() {
    const auto depart = grille(PLANEUR, true);
    Jeu tore = jeu(PLANEUR, true);
    verifier(verifierGrille(tore, *depart, 24), "Tore 6x6 : le planeur revient à sa place après 24 itérations");
}

// 2 = obstacle mort, 3 = obstacle vivant : ils ne changent jamais, mais comptent comme voisines.
void TestsEvolution::testerObstacles() {
    Jeu partie = jeu({"1 1 0 0", "1 2 0 0", "0 0 0 3"});
    partie.iterer();
    verifier(partie.getGrille().cellule(1, 1).getEtat().code() == 2, "Un obstacle mort avec 3 voisines reste mort");
    Jeu voisins = jeu({"3 0 0", "3 0 0", "3 0 0"});
    voisins.iterer();
    verifier(voisins.getGrille().cellule(1, 1).estVivante(), "Les obstacles vivants comptent comme voisines");
}

// Poser un planeur (catalogue()[0]) sur une grille qui contient un obstacle : l'obstacle reste.
void TestsEvolution::testerMotifs() {
    Jeu partie = jeu({"0 0 0 0 0", "0 0 0 0 0", "0 0 2 0 0", "0 0 0 0 0", "0 0 0 0 0"});
    partie.placerMotif(Motif::catalogue()[0], 0, 0);
    verifier(partie.getGrille().compterVivantes() == 4, "Planeur posé : l'obstacle mort au centre est conservé");
}

// Le clignotant ne s'arrête jamais tout seul : le jeu doit s'arrêter au nombre maximal (ici 3).
void TestsEvolution::testerFin() {
    Jeu partie = jeu({"0 1 0", "0 1 0", "0 1 0"});
    while (!partie.estTermine(3)) {
        partie.iterer();
    }
    verifier(partie.getIteration() == 3 && !partie.estStable(), "Un oscillateur s'arrête au nombre maximal d'itérations");
}

// Le calcul en parallèle doit donner exactement les mêmes grilles que le calcul sur un seul thread.
// 7 threads pour 60 lignes : les bandes n'ont pas toutes la même taille (8 ou 9 lignes).
void TestsEvolution::testerParallele() {
    verifier(memeEvolution(4, false), "Parallèle : 4 threads donnent les mêmes grilles qu'un seul thread");
    verifier(memeEvolution(7, true), "Parallèle : pareil sur un tore, avec 7 threads (bandes inégales)");
}

// Fait évoluer deux jeux identiques pendant 30 itérations, l'un sur 1 thread et l'autre sur
// « threads » threads, et vérifie qu'ils ont la même grille après chaque itération.
bool TestsEvolution::memeEvolution(int threads, bool torique) {
    Jeu seul = jeu(grilleMelangee(), torique);
    Jeu parallele = jeu(grilleMelangee(), torique);
    parallele.setThreads(threads);
    bool identiques = true;
    for (int i = 0; i < 30; ++i) {
        seul.iterer();
        parallele.iterer();
        identiques = identiques && seul.getGrille() == parallele.getGrille();
    }
    return identiques;
}

// Grille 60 x 60 remplie « au hasard », mais toujours de la même façon (formule fixe),
// pour que le test donne toujours le même résultat.
std::vector<std::string> TestsEvolution::grilleMelangee() {
    std::vector<std::string> rangees;
    for (int l = 0; l < 60; ++l) {
        std::string rangee = "0";
        for (int c = 1; c < 60; ++c) {
            rangee += ((l * 7 + c * 3 + l * c) % 5 == 0) ? " 1" : " 0";
        }
        rangees.push_back(rangee);
    }
    return rangees;
}

}  // namespace jdv::tests
