/**
 * @file Regle.h
 * @brief Hiérarchie des règles de calcul, indépendante de celle des états.
 *
 * Patron « Stratégie » : le jeu reçoit une règle abstraite. Pour changer
 * le comportement de l'automate, on ajoute une classe fille sans modifier
 * le reste du code (principe ouvert/fermé de SOLID).
 */
#ifndef JDV_METIER_REGLE_H
#define JDV_METIER_REGLE_H

#include <memory>
#include <string>

namespace jdv::metier {

/// Règle abstraite : décide des naissances et des survies.
class Regle {
public:
    virtual ~Regle() = default;

    /// Une cellule morte avec ce nombre de voisines vivantes devient-elle vivante ?
    virtual bool naissance(int voisinesVivantes) const = 0;
    /// Une cellule vivante avec ce nombre de voisines vivantes reste-t-elle vivante ?
    virtual bool survie(int voisinesVivantes) const = 0;
    /// Nom lisible de la règle (affiché dans l'interface).
    virtual std::string nom() const = 0;

    /// Crée la règle demandée (« conway ») ; lève std::invalid_argument sinon.
    static std::unique_ptr<Regle> creer(const std::string& nom);
};

/// Règle de Conway (B3/S23) : naissance avec 3 voisines, survie avec 2 ou 3.
class RegleConway : public Regle {
public:
    bool naissance(int voisinesVivantes) const override;
    bool survie(int voisinesVivantes) const override;
    std::string nom() const override;
};

}  // namespace jdv::metier

#endif
