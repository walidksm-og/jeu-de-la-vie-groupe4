// main.cpp
// Point d'entrée du programme : lit les options, lance l'application et affiche les erreurs.
#include <exception>
#include <iostream>

#include "presentation/Application.h"
#include "presentation/Options.h"

using jdv::presentation::Application;
using jdv::presentation::Options;

// argc = nombre de mots tapés dans le terminal, argv = ces mots.
// Exemple : ./jeu_de_la_vie exemples/enonce.txt --console  ->  argc = 3
int main(int argc, char* argv[]) {
    try {
        Options options = Options::analyser(argc, argv);  // lit ce que l'utilisateur a tapé
        Application application(options);
        application.lancer();                             // lance le mode console ou graphique
        return 0;                                         // 0 = tout s'est bien passé
    } catch (const std::exception& erreur) {
        // Toutes les erreurs (fichier absent, option fausse...) arrivent ici.
        std::cerr << "Erreur : " << erreur.what() << "\n\n" << Options::aide(argv[0]);
        return 1;                                         // 1 = le programme a échoué
    }
}
