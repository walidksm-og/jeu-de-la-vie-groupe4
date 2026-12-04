// Options.h
// Lecture des paramètres tapés par l'utilisateur dans le terminal (ligne de commande).
#ifndef JDV_PRESENTATION_OPTIONS_H
#define JDV_PRESENTATION_OPTIONS_H

#include <cstddef>
#include <string>
#include <vector>

namespace jdv::presentation {

/// Paramètres choisis par l'utilisateur au lancement du programme.
class Options {
public:
    /// Durée par défaut entre deux itérations en mode graphique, en millisecondes.
    static constexpr int DELAI_PAR_DEFAUT = 200;

    /// Lit les paramètres ; lève std::invalid_argument si une option est incorrecte.
    static Options analyser(int argc, char* argv[]);
    /// Texte d'aide affiché avec --aide (ou après une erreur).
    static std::string aide(const std::string& programme);

    /// Nom du programme, tel qu'il a été lancé.
    const std::string& getProgramme() const;
    /// Chemin du fichier de départ.
    const std::string& getFichier() const;
    /// Vrai avec --console.
    bool estModeConsole() const;
    /// Vrai avec --aide ou -h.
    bool demandeAide() const;
    /// Nombre maximal d'itérations (--iterations).
    int getIterations() const;
    /// Durée entre deux itérations en millisecondes (--delai).
    int getDelai() const;
    /// Vrai avec --torique.
    bool estTorique() const;
    /// Nombre de threads pour le calcul (--threads) ; 0 = un par cœur du processeur.
    int getThreads() const;

private:
    // Constructeur privé : on crée les options uniquement avec analyser().
    Options();
    void lireOption(const std::vector<std::string>& args, std::size_t& i);
    static int lireEntier(const std::vector<std::string>& args, std::size_t i);
    static const std::string& lireTexte(const std::vector<std::string>& args, std::size_t i);

    std::string programme;
    std::string fichier;
    bool console;
    bool aideDemandee;
    int iterations;
    int delai;
    bool torique;
    int threads;
};

}  // namespace jdv::presentation

#endif
