// Mode.h
// Ce que les deux modes de fonctionnement (console et graphique) ont en commun.
#ifndef JDV_PRESENTATION_MODE_H
#define JDV_PRESENTATION_MODE_H

#include "metier/Jeu.h"

namespace jdv::presentation {

/// Mode de fonctionnement abstrait. L'application utilise un Mode sans savoir
/// s'il s'agit de la console ou de la fenêtre graphique (polymorphisme).
class Mode {
public:
    virtual ~Mode() = default;
    /// Fait tourner la simulation jusqu'à la fin (= 0 : chaque mode écrit sa version).
    virtual void executer(metier::Jeu& jeu) = 0;
};

}  // namespace jdv::presentation

#endif
