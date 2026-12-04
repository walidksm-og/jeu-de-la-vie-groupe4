#include "presentation/Options.h"

#include <stdexcept>

#include "metier/Jeu.h"

namespace jdv::presentation {

// Valeurs par défaut, utilisées si l'utilisateur ne précise rien.
Options::Options()
    : programme("jeu_de_la_vie"), console(false), aideDemandee(false),
      iterations(metier::Jeu::ITERATIONS_PAR_DEFAUT), delai(DELAI_PAR_DEFAUT), torique(false),
      threads(0) {}

// Lit tous les mots tapés après le nom du programme, un par un.
Options Options::analyser(int argc, char* argv[]) {
    Options options;
    if (argc > 0) { options.programme = argv[0]; }  // argv[0] = nom du programme
    // On copie argv[1] ... argv[argc - 1] dans un tableau de textes, plus simple à utiliser.
    const std::vector<std::string> args(argv + 1, argv + argc);
    for (std::size_t i = 0; i < args.size(); ++i) {
        options.lireOption(args, i);
    }
    if (options.fichier.empty() && !options.aideDemandee) {
        throw std::invalid_argument("Aucun fichier d'entrée indiqué");
    }
    return options;
}

std::string Options::aide(const std::string& programme) {
    return "Usage : " + programme + " <fichier> [options]\n"
           "  --console          mode console : écrit chaque itération dans <nom>_out/\n"
           "  --iterations N     nombre maximal d'itérations (défaut : 100)\n"
           "  --delai MS         durée entre deux itérations en mode graphique (défaut : 200)\n"
           "  --torique          grille torique (les bords opposés sont voisins)\n"
           "  --threads N        nombre de threads pour le calcul (défaut : un par cœur)\n"
           "  --aide             affiche cette aide\n";
}

// Regarde le mot numéro i. Pour les options suivies d'une valeur (--iterations 50),
// on avance i d'une case (++i) pour lire aussi la valeur.
// Un mot qui ne commence pas par « -- » est le nom du fichier (un seul autorisé).
void Options::lireOption(const std::vector<std::string>& args, std::size_t& i) {
    const std::string& option = args[i];
    if (option == "--console") { console = true; }
    else if (option == "--iterations") { iterations = lireEntier(args, ++i); }
    else if (option == "--delai") { delai = lireEntier(args, ++i); }
    else if (option == "--torique") { torique = true; }
    else if (option == "--threads") { threads = lireEntier(args, ++i); }
    else if (option == "--aide" || option == "-h") { aideDemandee = true; }
    else if (fichier.empty() && option.substr(0, 2) != "--") { fichier = option; }
    else { throw std::invalid_argument("Option inconnue ou en double : " + option); }
}

// Lit un nombre entier positif. On vérifie que le texte ne contient que des chiffres
// (9 au plus, pour ne pas dépasser la taille d'un int) avant de le convertir avec std::stoi.
int Options::lireEntier(const std::vector<std::string>& args, std::size_t i) {
    const std::string& texte = lireTexte(args, i);
    bool valide = !texte.empty() && texte.size() <= 9;
    for (char caractere : texte) {
        if (caractere < '0' || caractere > '9') { valide = false; }
    }
    if (!valide || std::stoi(texte) < 1) {
        throw std::invalid_argument("Nombre entier positif attendu au lieu de « " + texte + " »");
    }
    return std::stoi(texte);  // std::stoi transforme le texte "50" en nombre 50
}

// Renvoie la valeur qui suit une option ; erreur si l'utilisateur l'a oubliée.
const std::string& Options::lireTexte(const std::vector<std::string>& args, std::size_t i) {
    if (i >= args.size()) {
        throw std::invalid_argument("Valeur manquante après " + args[i - 1]);
    }
    return args[i];
}

// Accesseurs (getters) : ils donnent la valeur d'un attribut sans permettre de la modifier.
const std::string& Options::getProgramme() const { return programme; }
const std::string& Options::getFichier() const { return fichier; }
bool Options::estModeConsole() const { return console; }
bool Options::demandeAide() const { return aideDemandee; }
int Options::getIterations() const { return iterations; }
int Options::getDelai() const { return delai; }
bool Options::estTorique() const { return torique; }
int Options::getThreads() const { return threads; }

}  // namespace jdv::presentation
