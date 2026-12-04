// Regle.h
// La règle du jeu : elle dit quand une cellule naît et quand elle survit.
//
// Idée (patron de conception « Stratégie ») : le jeu reçoit une règle, sans savoir
// laquelle. Pour inventer une nouvelle règle, il suffirait d'ajouter une classe fille,
// sans modifier le reste du code (principe ouvert/fermé de SOLID).
// Cette hiérarchie est indépendante de celle des états (EtatCellule).
#ifndef JDV_METIER_REGLE_H
#define JDV_METIER_REGLE_H

#include <string>

namespace jdv::metier {

/// Classe mère abstraite des règles (= 0 : méthodes que les filles doivent écrire).
class Regle {
public:
    virtual ~Regle() = default;

    /// Une cellule morte avec ce nombre de voisines vivantes devient-elle vivante ?
    virtual bool naissance(int voisinesVivantes) const = 0;
    /// Une cellule vivante avec ce nombre de voisines vivantes reste-t-elle vivante ?
    virtual bool survie(int voisinesVivantes) const = 0;
    /// Nom de la règle, affiché à l'écran.
    virtual std::string nom() const = 0;
};

/// Règle de Conway (B3/S23) : naissance avec 3 voisines, survie avec 2 ou 3.
class RegleConway : public Regle {
public:
    /// Vrai avec exactement 3 voisines.
    bool naissance(int voisinesVivantes) const override;
    /// Vrai avec 2 ou 3 voisines.
    bool survie(int voisinesVivantes) const override;
    /// « Conway B3/S23 ».
    std::string nom() const override;
};

}  // namespace jdv::metier

#endif
