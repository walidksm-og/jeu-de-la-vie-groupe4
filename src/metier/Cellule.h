/**
 * @file Cellule.h
 * @brief Une case de la grille, qui connaît son état actuel et son prochain état.
 */
#ifndef JDV_METIER_CELLULE_H
#define JDV_METIER_CELLULE_H

#include "metier/EtatCellule.h"

namespace jdv::metier {

class Regle;

/// Cellule de la grille. Le calcul se fait en deux temps (préparer puis appliquer)
/// pour que toutes les cellules évoluent en même temps, à partir de la même grille.
class Cellule {
public:
    /// Crée une cellule morte par défaut.
    Cellule();
    explicit Cellule(const EtatCellule& etat);

    bool estVivante() const;
    const EtatCellule& getEtat() const;
    void setEtat(const EtatCellule& nouvelEtat);

    /// Calcule l'état suivant sans encore le montrer aux autres cellules.
    void preparer(const Regle& regle, int voisinesVivantes);
    /// Passe à l'état préparé ; renvoie vrai si l'état a changé.
    bool appliquer();

private:
    const EtatCellule* etat;          ///< état partagé (jamais détruit par la cellule)
    const EtatCellule* prochainEtat;  ///< état calculé par preparer()
};

}  // namespace jdv::metier

#endif
