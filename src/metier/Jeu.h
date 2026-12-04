// Jeu.h
// Le cœur du programme : une grille, une règle et un compteur d'itérations.
#ifndef JDV_METIER_JEU_H
#define JDV_METIER_JEU_H

#include <memory>

#include "metier/CalculParallele.h"
#include "metier/Grille.h"
#include "metier/Regle.h"

namespace jdv::metier {

class Motif;

/// Le jeu de la vie. Il possède sa grille et sa règle (composition) : il les reçoit
/// dans des std::unique_ptr, qui les détruiront automatiquement avec le jeu.
/// La console et la fenêtre graphique ne connaissent que cette classe et la grille.
class Jeu {
public:
    /// Nombre d'itérations utilisé si l'utilisateur n'en précise pas.
    static constexpr int ITERATIONS_PAR_DEFAUT = 100;

    /// Lève std::invalid_argument si la grille ou la règle est absente.
    Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle);

    /// Calcule l'itération suivante ; renvoie faux si l'automate n'évolue plus.
    bool iterer();
    /// Vrai si l'automate n'évolue plus ou si iterationsMax itérations ont été faites.
    bool estTermine(int iterationsMax) const;
    /// Vrai si la dernière itération n'a rien changé.
    bool estStable() const;
    /// Numéro de l'itération actuelle (0 au départ).
    int getIteration() const;
    /// La grille, en lecture seule.
    const Grille& getGrille() const;
    /// La règle utilisée, en lecture seule.
    const Regle& getRegle() const;
    /// Ajoute un motif pendant la simulation (l'automate peut alors évoluer à nouveau).
    void placerMotif(const Motif& motif, int ligne, int colonne);
    /// Choisit le nombre de threads du calcul (1 au départ, 0 = un par cœur du processeur).
    void setThreads(int nombre);
    /// Nombre de threads utilisés pour calculer une itération.
    int getThreads() const;

private:
    std::unique_ptr<Grille> grille;
    std::unique_ptr<Regle> regle;
    CalculParallele calcul;  // comment répartir le calcul d'une itération entre les threads
    int iteration;
    bool stable;
};

}  // namespace jdv::metier

#endif
