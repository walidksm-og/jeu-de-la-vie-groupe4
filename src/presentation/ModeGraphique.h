// ModeGraphique.h
// Mode graphique : la simulation s'anime dans une fenêtre SFML.
#ifndef JDV_PRESENTATION_MODE_GRAPHIQUE_H
#define JDV_PRESENTATION_MODE_GRAPHIQUE_H

#include <cstddef>
#include <string>

#include "presentation/Mode.h"
#include "presentation/VueSfml.h"

namespace jdv::presentation {

/// Chef d'orchestre du mode graphique : il reçoit les actions de la fenêtre (VueSfml)
/// et les applique au jeu. La fenêtre ne modifie jamais le jeu elle-même.
class ModeGraphique : public Mode {
public:
    /// Délai minimal entre deux itérations, en millisecondes.
    static constexpr int DELAI_MIN = 10;
    /// Délai maximal entre deux itérations, en millisecondes.
    static constexpr int DELAI_MAX = 5000;

    /// delai = durée entre deux itérations, en millisecondes.
    ModeGraphique(int delai, int iterationsMax);
    /// Boucle de la fenêtre : lit le clavier et la souris, avance, dessine.
    void executer(metier::Jeu& jeu) override;

private:
    int delai;
    int iterationsMax;
    bool enPause;
    std::size_t motifChoisi;  // numéro du motif dans Motif::catalogue()

    void traiter(Action action, metier::Jeu& jeu, const VueSfml& vue);
    // Calcule une itération si le délai est écoulé (et si le jeu n'est ni en pause ni terminé).
    void avancer(metier::Jeu& jeu, sf::Clock& horloge) const;
    void poserMotif(metier::Jeu& jeu, const VueSfml& vue) const;
    std::string titre(const metier::Jeu& jeu) const;
};

}  // namespace jdv::presentation

#endif
