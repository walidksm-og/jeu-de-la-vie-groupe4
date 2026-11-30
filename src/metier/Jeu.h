/**
 * @file Jeu.h
 * @brief Point d'entrée de la logique métier : une grille, une règle, un compteur d'itérations.
 */
#ifndef JDV_METIER_JEU_H
#define JDV_METIER_JEU_H

#include <memory>

#include "metier/Grille.h"
#include "metier/Regle.h"

namespace jdv::metier {

/// Le jeu de la vie. Il possède sa grille et sa règle (composition, via std::unique_ptr).
/// L'interface graphique et la console ne connaissent que cette classe et la grille.
class Jeu {
public:
    /// Nombre d'itérations utilisé si l'utilisateur n'en précise pas (attribut de classe).
    static constexpr int ITERATIONS_PAR_DEFAUT = 100;

    /// Lève std::invalid_argument si la grille ou la règle est absente.
    Jeu(std::unique_ptr<Grille> grille, std::unique_ptr<Regle> regle);

    /// Calcule l'itération suivante ; renvoie faux si l'automate n'évolue plus.
    bool iterer();
    /// Vrai si l'automate n'évolue plus ou si iterationsMax itérations ont été faites.
    bool estTermine(int iterationsMax) const;
    bool estStable() const;
    int getIteration() const;
    const Grille& getGrille() const;
    const Regle& getRegle() const;

private:
    std::unique_ptr<Grille> grille;
    std::unique_ptr<Regle> regle;
    int iteration;
    bool stable;
};

}  // namespace jdv::metier

#endif
