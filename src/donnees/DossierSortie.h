// DossierSortie.h
// Couche données : le dossier « <nom_du_fichier_d_entree>_out » du mode console.
#ifndef JDV_DONNEES_DOSSIER_SORTIE_H
#define JDV_DONNEES_DOSSIER_SORTIE_H

#include <string>

#include "metier/Grille.h"

namespace jdv::donnees {

/// Crée le dossier de résultats et y enregistre une grille par itération.
/// Exemple : « exemples/planeur.txt » donne le dossier « planeur_out/ »
/// (dans le dossier courant), qui contient iteration_1.txt, iteration_2.txt...
class DossierSortie {
public:
    /// Crée le dossier s'il n'existe pas ; lève ErreurFichier en cas d'échec.
    explicit DossierSortie(const std::string& fichierEntree);

    /// Écrit la grille dans « iteration_<n>.txt ».
    void enregistrer(const metier::Grille& grille, int iteration) const;
    /// Chemin du dossier, par exemple « planeur_out ».
    const std::string& getChemin() const;

private:
    std::string chemin;
};

}  // namespace jdv::donnees

#endif
