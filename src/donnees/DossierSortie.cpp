#include "donnees/DossierSortie.h"

#include <filesystem>
#include <system_error>

#include "donnees/FichierGrille.h"

namespace jdv::donnees {

// stem() garde seulement le nom du fichier, sans le dossier ni l'extension :
// « exemples/planeur.txt » donne « planeur », donc le dossier « planeur_out ».
DossierSortie::DossierSortie(const std::string& fichierEntree)
    : chemin(std::filesystem::path(fichierEntree).stem().string() + "_out") {
    std::error_code erreur;  // reçoit l'erreur éventuelle au lieu de lever une exception
    std::filesystem::create_directories(chemin, erreur);
    if (erreur) {
        throw ErreurFichier("Impossible de créer le dossier « " + chemin + " »");
    }
}

// Exemple : itération 3 dans le dossier planeur_out donne « planeur_out/iteration_3.txt ».
void DossierSortie::enregistrer(const metier::Grille& grille, int iteration) const {
    FichierGrille::sauvegarder(grille, chemin + "/iteration_" + std::to_string(iteration) + ".txt");
}

const std::string& DossierSortie::getChemin() const {
    return chemin;
}

}  // namespace jdv::donnees
