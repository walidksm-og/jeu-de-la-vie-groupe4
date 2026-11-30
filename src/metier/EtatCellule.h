/**
 * @file EtatCellule.h
 * @brief Hiérarchie des états d'une cellule : vivant et mort.
 *
 * Patron de conception « État » : chaque état sait calculer l'état suivant
 * en interrogeant la règle du jeu. Un état ne contient aucune donnée propre
 * à une cellule : une seule instance de chaque état est partagée par toutes
 * les cellules (allocation statique, donc aucune fuite mémoire possible).
 */
#ifndef JDV_METIER_ETAT_CELLULE_H
#define JDV_METIER_ETAT_CELLULE_H

namespace jdv::metier {

class Regle;

/// État abstrait d'une cellule (classe de base de la hiérarchie).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

    /// Vrai si la cellule compte comme vivante pour ses voisines.
    virtual bool estVivante() const = 0;
    /// État de la cellule à l'itération suivante, selon la règle.
    virtual const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const = 0;
    /// Code du fichier : 0 mort, 1 vivant.
    virtual int code() const = 0;

    /// Retrouve l'état d'un code de fichier ; nullptr si le code est inconnu.
    static const EtatCellule* depuisCode(int code);

protected:
    EtatCellule() = default;
};

/// Cellule vivante : elle survit ou meurt selon la règle.
class EtatVivant : public EtatCellule {
public:
    static const EtatVivant& instance();
    bool estVivante() const override;
    const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const override;
    int code() const override;

private:
    EtatVivant() = default;
};

/// Cellule morte : elle naît ou reste morte selon la règle.
class EtatMort : public EtatCellule {
public:
    static const EtatMort& instance();
    bool estVivante() const override;
    const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const override;
    int code() const override;

private:
    EtatMort() = default;
};

}  // namespace jdv::metier

#endif
