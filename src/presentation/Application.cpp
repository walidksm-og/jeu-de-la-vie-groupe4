#include "presentation/Application.h"

#include <iostream>
#include <utility>

#include "donnees/FichierGrille.h"
#include "presentation/ModeConsole.h"
#include "presentation/ModeGraphique.h"

namespace jdv::presentation {

Application::Application(Options options) : options(options) {}

void Application::lancer() {
    if (options.demandeAide()) {
        std::cout << Options::aide(options.getProgramme());
        return;
    }
    std::unique_ptr<metier::Jeu> jeu = creerJeu();
    std::unique_ptr<Mode> mode = creerMode();
    // mode est un pointeur vers la classe mère Mode : c'est la version console ou graphique
    // de executer() qui est appelée, selon l'objet créé (polymorphisme).
    mode->executer(*jeu);
}

// Le jeu = la grille lue dans le fichier + la règle de Conway, calculé sur plusieurs threads.
std::unique_ptr<metier::Jeu> Application::creerJeu() const {
    std::unique_ptr<metier::Grille> grille =
        donnees::FichierGrille::charger(options.getFichier(), options.estTorique());
    std::unique_ptr<metier::Regle> regle = std::make_unique<metier::RegleConway>();
    auto jeu = std::make_unique<metier::Jeu>(std::move(grille), std::move(regle));
    jeu->setThreads(options.getThreads());
    return jeu;
}

// Mode console si l'utilisateur a mis --console, sinon mode graphique.
std::unique_ptr<Mode> Application::creerMode() const {
    if (options.estModeConsole()) {
        return std::make_unique<ModeConsole>(options.getFichier(), options.getIterations(), std::cout);
    }
    return std::make_unique<ModeGraphique>(options.getDelai(), options.getIterations());
}

}  // namespace jdv::presentation
