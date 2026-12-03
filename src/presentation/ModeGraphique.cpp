#include "presentation/ModeGraphique.h"

#include <algorithm>

#include "metier/Motif.h"

namespace jdv::presentation {

using metier::Motif;

// std::clamp garde le délai entre DELAI_MIN et DELAI_MAX (une valeur trop grande devient 5000).
ModeGraphique::ModeGraphique(int delai, int iterationsMax)
    : delai(std::clamp(delai, DELAI_MIN, DELAI_MAX)), iterationsMax(iterationsMax),
      enPause(false), motifChoisi(0) {}

// Boucle principale, environ 60 fois par seconde tant que la fenêtre est ouverte :
// 1) lire le clavier et la souris, 2) avancer le jeu si c'est l'heure, 3) redessiner.
void ModeGraphique::executer(metier::Jeu& jeu) {
    VueSfml vue(jeu.getGrille().getLignes(), jeu.getGrille().getColonnes());
    sf::Clock horloge;  // chronomètre : la simulation démarre dès l'ouverture de la fenêtre
    while (vue.estOuverte()) {
        for (Action action : vue.lireActions()) {
            traiter(action, jeu, vue);
        }
        avancer(jeu, horloge);
        vue.afficher(jeu.getGrille(), titre(jeu));
    }
}

// On calcule une itération seulement si le délai est écoulé, si on n'est pas en pause
// et si le jeu n'est pas fini. Puis on remet le chronomètre à zéro.
void ModeGraphique::avancer(metier::Jeu& jeu, sf::Clock& horloge) const {
    bool delaiEcoule = horloge.getElapsedTime().asMilliseconds() >= delai;
    if (!enPause && delaiEcoule && !jeu.estTermine(iterationsMax)) {
        jeu.iterer();
        horloge.restart();
    }
}

// Ce que fait chaque action de l'utilisateur.
// Pour MotifSuivant, % (reste de la division) fait revenir au premier motif après le dernier.
void ModeGraphique::traiter(Action action, metier::Jeu& jeu, const VueSfml& vue) {
    switch (action) {
        case Action::Pause: enPause = !enPause; break;                         // pause / reprise
        case Action::Accelerer: delai = std::max(DELAI_MIN, delai / 2); break;  // 2 fois plus vite
        case Action::Ralentir: delai = std::min(DELAI_MAX, delai * 2); break;   // 2 fois plus lent
        case Action::MotifSuivant: motifChoisi = (motifChoisi + 1) % Motif::catalogue().size(); break;
        case Action::PoserMotif: poserMotif(jeu, vue); break;
        case Action::Pas: jeu.iterer(); break;                                  // une seule itération
    }
}

// Pose le motif choisi à l'endroit de la souris (si elle est dans la fenêtre).
void ModeGraphique::poserMotif(metier::Jeu& jeu, const VueSfml& vue) const {
    int ligne = 0;
    int colonne = 0;
    if (vue.celluleSouris(ligne, colonne)) {
        jeu.placerMotif(Motif::catalogue()[motifChoisi], ligne, colonne);
    }
}

// Texte affiché dans la barre de titre de la fenêtre.
std::string ModeGraphique::titre(const metier::Jeu& jeu) const {
    std::string texte = "Jeu de la vie - itération " + std::to_string(jeu.getIteration())
                        + " - délai " + std::to_string(delai) + " ms - motif : "
                        + Motif::catalogue()[motifChoisi].getNom();
    if (jeu.estTermine(iterationsMax) && jeu.estStable()) {
        texte += " - STABLE";
    } else if (jeu.estTermine(iterationsMax)) {
        texte += " - FIN (maximum atteint)";
    }
    if (enPause) { texte += " - PAUSE"; }
    return texte;
}

}  // namespace jdv::presentation
