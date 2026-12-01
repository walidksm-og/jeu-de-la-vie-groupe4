// Cellule.h
// Une case de la grille. Elle connaît son état actuel et son prochain état.
#ifndef JDV_METIER_CELLULE_H
#define JDV_METIER_CELLULE_H

#include "metier/EtatCellule.h"

namespace jdv::metier {

class Regle;

/// Cellule de la grille.
/// Le calcul se fait en deux temps : d'abord preparer() pour toutes les cellules,
/// puis appliquer() pour toutes. Ainsi, toutes les cellules changent en même temps,
/// à partir de la même grille de départ.
class Cellule {
public:
    /// Crée une cellule morte.
    Cellule();
    /// Crée une cellule avec l'état donné (explicit : pas de conversion automatique).
    explicit Cellule(const EtatCellule& etat);

    /// Vrai si la cellule est vivante (ou obstacle vivant).
    bool estVivante() const;
    /// Renvoie l'état actuel de la cellule.
    const EtatCellule& getEtat() const;
    /// Change l'état de la cellule tout de suite.
    void setEtat(const EtatCellule& nouvelEtat);

    /// Calcule l'état suivant, sans encore le montrer aux autres cellules.
    void preparer(const Regle& regle, int voisinesVivantes);
    /// Passe à l'état préparé ; renvoie vrai si l'état a changé.
    bool appliquer();

private:
    const EtatCellule* etat;          // état actuel (partagé, la cellule ne le détruit jamais)
    const EtatCellule* prochainEtat;  // état calculé par preparer()
};

}  // namespace jdv::metier

#endif
