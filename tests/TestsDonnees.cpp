#include "TestsDonnees.h"

#include <cstdio>
#include <filesystem>
#include <sstream>

#include "donnees/DossierSortie.h"
#include "donnees/FichierGrille.h"

namespace jdv::tests {

using donnees::ErreurFichier;
using donnees::FichierGrille;

TestsDonnees::TestsDonnees() : SuiteDeTests("Fichiers : lecture, écriture et erreurs") {}

void TestsDonnees::executer() {
    testerLectureEnonce();
    testerEcriture();
    testerErreursEntete();
    testerErreursCellules();
    testerFichierAbsent();
    testerSauvegarde();
    testerFichiersReference();
    testerDossierSortie();
}

// L'exemple de l'énoncé (5 lignes, 10 colonnes, un planeur) doit être lu correctement.
// « \n » dans le texte = passage à la ligne.
void TestsDonnees::testerLectureEnonce() {
    std::istringstream texte("5 10\n0 0 1 0 0 0 0 0 0 0\n0 0 0 1 0 0 0 0 0 0\n0 1 1 1 0 0 0 0 0 0\n"
                             "0 0 0 0 0 0 0 0 0 0\n0 0 0 0 0 0 0 0 0 0\n");
    const auto lue = FichierGrille::lire(texte);
    verifier(lue->getLignes() == 5 && lue->getColonnes() == 10, "Exemple de l'énoncé : grille 5 x 10 lue");
    verifier(lue->compterVivantes() == 5 && lue->cellule(0, 2).estVivante(), "Exemple de l'énoncé : 5 cellules vivantes");
}

// On écrit une grille dans un texte et on vérifie le résultat caractère par caractère.
void TestsDonnees::testerEcriture() {
    std::ostringstream texte;
    FichierGrille::ecrire(*grille({"0 1 0", "2 0 3"}), texte);
    verifier(texte.str() == "2 3\n0 1 0\n2 0 3\n", "Écriture au format de l'énoncé (avec les obstacles 2 et 3)");
}

// Première ligne incorrecte : le fichier doit être refusé.
void TestsDonnees::testerErreursEntete() {
    verifier(estRefuse(""), "Fichier vide refusé");
    verifier(estRefuse("5\n0 0 0 0 0\n"), "Première ligne avec une seule dimension refusée");
    verifier(estRefuse("-2 3\n"), "Dimension négative refusée");
    verifier(estRefuse("2000 2\n"), "Dimension trop grande refusée (plus de 1000)");
    verifier(estRefuse("2 2 2\n0 0\n0 0\n"), "Première ligne avec trois nombres refusée");
}

// Rangées incorrectes : le fichier doit être refusé.
void TestsDonnees::testerErreursCellules() {
    verifier(estRefuse("2 2\n0 7\n0 0\n"), "Valeur hors de 0 à 3 refusée");
    verifier(estRefuse("2 2\n0 a\n0 0\n"), "Lettre à la place d'un nombre refusée");
    verifier(estRefuse("2 2\n0\n0 0\n"), "Rangée trop courte refusée");
    verifier(estRefuse("2 2\n0 0 1\n0 0\n"), "Rangée trop longue refusée");
    verifier(estRefuse("3 2\n0 0\n0 0\n"), "Rangée manquante refusée");
    verifier(estRefuse("1 2\n0 0\n1 1\n"), "Données en trop après la grille refusées");
}

// Un fichier qui n'existe pas doit donner une ErreurFichier, pas un plantage.
void TestsDonnees::testerFichierAbsent() {
    bool refuse = false;
    try {
        FichierGrille::charger("fichier_qui_n_existe_pas.txt");
    } catch (const ErreurFichier&) {
        refuse = true;
    }
    verifier(refuse, "Fichier inexistant : erreur claire au lieu d'un plantage");
}

// On enregistre une grille dans un fichier, on la relit, puis on supprime le fichier.
void TestsDonnees::testerSauvegarde() {
    const std::string chemin = "test_sauvegarde.tmp";
    const auto origine = grille({"1 0 3", "0 2 1"});
    FichierGrille::sauvegarder(*origine, chemin);
    const auto relue = FichierGrille::charger(chemin);
    std::remove(chemin.c_str());  // supprime le fichier temporaire
    verifier(*relue == *origine, "Sauvegarde puis relecture : grille identique");
}

// Fichiers de tests/donnees/ : grille de départ et grille attendue après n itérations.
void TestsDonnees::testerFichiersReference() {
    verifier(comparerFichiers("planeur.txt", "planeur_attendu_4.txt", 4),
             "Fichiers de référence : planeur après 4 itérations");
    verifier(comparerFichiers("clignotant.txt", "clignotant_attendu_1.txt", 1),
             "Fichiers de référence : clignotant après 1 itération");
}

// Le mode console doit créer le dossier essai_sortie_out et le fichier iteration_1.txt.
void TestsDonnees::testerDossierSortie() {
    const donnees::DossierSortie dossier("donnees/essai_sortie.txt");
    dossier.enregistrer(*grille({"1 0", "0 1"}), 1);
    bool existe = std::filesystem::exists("essai_sortie_out/iteration_1.txt");
    std::filesystem::remove_all("essai_sortie_out");  // on fait le ménage après le test
    verifier(dossier.getChemin() == "essai_sortie_out" && existe,
             "Mode console : dossier <nom>_out et fichier iteration_1.txt créés");
}

// Essaie de lire le texte : renvoie vrai si la lecture lève une ErreurFichier.
bool TestsDonnees::estRefuse(const std::string& contenu) {
    std::istringstream texte(contenu);
    try {
        FichierGrille::lire(texte);
    } catch (const ErreurFichier&) {
        return true;
    }
    return false;
}

// Charge les deux fichiers, fait avancer le jeu, puis compare avec verifierGrille().
bool TestsDonnees::comparerFichiers(const std::string& initial, const std::string& attendu, int iterations) {
    try {
        metier::Jeu partie(FichierGrille::charger("tests/donnees/" + initial), std::make_unique<metier::RegleConway>());
        return verifierGrille(partie, *FichierGrille::charger("tests/donnees/" + attendu), iterations);
    } catch (const ErreurFichier&) {
        return false;  // fichier absent : lancer les tests depuis la racine du projet (make test)
    }
}

}  // namespace jdv::tests
