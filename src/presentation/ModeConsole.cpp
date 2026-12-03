#include "presentation/ModeConsole.h"

#include <ostream>

namespace jdv::presentation {

// Le dossier <nom>_out est créé dès la construction du mode console.
ModeConsole::ModeConsole(const std::string& fichierEntree, int iterationsMax, std::ostream& sortie)
    : dossier(fichierEntree), iterationsMax(iterationsMax), sortie(sortie) {}

// On affiche la grille de départ (itération 0), puis on boucle :
// tant que le jeu n'est pas terminé et qu'il évolue encore, on enregistre et on affiche.
void ModeConsole::executer(metier::Jeu& jeu) {
    afficher(jeu.getGrille(), 0);
    while (!jeu.estTermine(iterationsMax) && jeu.iterer()) {
        dossier.enregistrer(jeu.getGrille(), jeu.getIteration());
        afficher(jeu.getGrille(), jeu.getIteration());
    }
    afficherBilan(jeu);
}

// Affiche le numéro de l'itération, puis la grille (si elle n'est pas trop large).
void ModeConsole::afficher(const metier::Grille& grille, int iteration) const {
    sortie << "Itération " << iteration << " : " << grille.compterVivantes() << " cellule(s) vivante(s)\n";
    if (grille.getColonnes() > LARGEUR_MAX_AFFICHAGE) {
        return;  // trop large pour le terminal : on s'arrête au résumé
    }
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            sortie << symbole(grille.cellule(l, c).getEtat());
        }
        sortie << '\n';
    }
}

// Dernier message : pourquoi la simulation s'est arrêtée, et où sont les fichiers.
void ModeConsole::afficherBilan(const metier::Jeu& jeu) const {
    if (jeu.estStable()) {
        sortie << "Fin : l'automate n'évolue plus";
    } else {
        sortie << "Fin : nombre maximal d'itérations atteint";
    }
    sortie << " (" << jeu.getIteration() << " itération(s), règle " << jeu.getRegle().nom() << ").\n";
    sortie << "Résultats enregistrés dans le dossier " << dossier.getChemin() << "/\n";
}

// Caractère affiché pour chaque état : # vivante, . morte, @ obstacle vivant, x obstacle mort.
char ModeConsole::symbole(const metier::EtatCellule& etat) {
    if (etat.estObstacle() && etat.estVivante()) {
        return '@';
    }
    if (etat.estObstacle()) {
        return 'x';
    }
    if (etat.estVivante()) {
        return '#';
    }
    return '.';
}

}  // namespace jdv::presentation
