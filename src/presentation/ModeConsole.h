// ModeConsole.h
// Mode console : affiche les itérations dans le terminal et les enregistre dans <fichier>_out/.
#ifndef JDV_PRESENTATION_MODE_CONSOLE_H
#define JDV_PRESENTATION_MODE_CONSOLE_H

#include <iosfwd>
#include <string>

#include "donnees/DossierSortie.h"
#include "presentation/Mode.h"

namespace jdv::presentation {

/// Calcule les n premières itérations, écrit chacune dans un fichier et les affiche.
class ModeConsole : public Mode {
public:
    /// Au-delà de cette largeur, on n'affiche qu'une ligne de résumé par itération.
    static constexpr int LARGEUR_MAX_AFFICHAGE = 80;

    /// sortie = où écrire le texte (std::cout pour le terminal).
    ModeConsole(const std::string& fichierEntree, int iterationsMax, std::ostream& sortie);
    /// Boucle du mode console : itère, enregistre et affiche jusqu'à la fin.
    void executer(metier::Jeu& jeu) override;

private:
    donnees::DossierSortie dossier;
    int iterationsMax;
    std::ostream& sortie;

    void afficher(const metier::Grille& grille, int iteration) const;
    void afficherBilan(const metier::Jeu& jeu) const;
    static char symbole(const metier::EtatCellule& etat);
};

}  // namespace jdv::presentation

#endif
