// Application.h
// Crée les objets du programme à partir des options, puis lance le mode choisi.
#ifndef JDV_PRESENTATION_APPLICATION_H
#define JDV_PRESENTATION_APPLICATION_H

#include <memory>

#include "metier/Jeu.h"
#include "presentation/Mode.h"
#include "presentation/Options.h"

namespace jdv::presentation {

/// Construit le jeu (grille lue dans le fichier + règle) et le mode, puis les relie.
class Application {
public:
    /// Garde les options choisies par l'utilisateur.
    explicit Application(Options options);
    /// Affiche l'aide si elle est demandée ; sinon charge le fichier et lance la simulation.
    /// Lève une exception en cas d'erreur.
    void lancer();

private:
    Options options;

    std::unique_ptr<metier::Jeu> creerJeu() const;
    std::unique_ptr<Mode> creerMode() const;
};

}  // namespace jdv::presentation

#endif
