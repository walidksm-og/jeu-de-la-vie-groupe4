// EtatCellule.h
// Les différents états possibles d'une cellule : vivante, morte, ou obstacle.
//
// Idée (patron de conception « État ») : chaque état sait lui-même quel sera
// l'état suivant de la cellule. La cellule n'a donc pas besoin de faire des
// « if vivante ... else ... » : elle demande simplement à son état.
//
// Un état ne contient aucune information propre à une cellule. On crée donc
// un seul objet par état, partagé par toutes les cellules de la grille.
#ifndef JDV_METIER_ETAT_CELLULE_H
#define JDV_METIER_ETAT_CELLULE_H

namespace jdv::metier {

class Regle;  // on dit juste que la classe Regle existe (elle est définie dans Regle.h)

/// Classe mère abstraite de tous les états d'une cellule.
class EtatCellule {
public:
    virtual ~EtatCellule() = default;
    // On interdit la copie (= delete) : chaque état doit rester unique.
    EtatCellule(const EtatCellule&) = delete;
    EtatCellule& operator=(const EtatCellule&) = delete;

    /// Vrai si la cellule compte comme vivante pour ses voisines.
    virtual bool estVivante() const = 0;
    /// Vrai si l'état ne change jamais (cellule obstacle).
    virtual bool estObstacle() const;
    /// Donne l'état de la cellule à l'itération suivante, en demandant à la règle.
    virtual const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const = 0;
    /// Chiffre écrit dans les fichiers : 0 mort, 1 vivant, 2 obstacle mort, 3 obstacle vivant.
    virtual int code() const = 0;

    /// Donne l'état qui correspond à un chiffre du fichier, ou nullptr si le chiffre est inconnu.
    static const EtatCellule* depuisCode(int code);

protected:
    // Constructeur protégé : seules les classes filles peuvent créer un état.
    EtatCellule() = default;
};

/// Cellule vivante : elle survit ou meurt selon la règle.
class EtatVivant : public EtatCellule {
public:
    /// Renvoie l'unique objet « vivant » du programme.
    static const EtatVivant& instance();
    /// Toujours vrai.
    bool estVivante() const override;
    /// Reste vivante si la règle dit qu'elle survit, sinon devient morte.
    const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const override;
    /// Toujours 1.
    int code() const override;

private:
    // Constructeur privé : on passe obligatoirement par instance().
    EtatVivant() = default;
};

/// Cellule morte : elle naît ou reste morte selon la règle.
class EtatMort : public EtatCellule {
public:
    /// Renvoie l'unique objet « mort » du programme.
    static const EtatMort& instance();
    /// Toujours faux.
    bool estVivante() const override;
    /// Devient vivante si la règle dit qu'elle naît, sinon reste morte.
    const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const override;
    /// Toujours 0.
    int code() const override;

private:
    EtatMort() = default;
};

/// Cellule obstacle (extension) : son état, vivant ou mort, ne change jamais.
class EtatObstacle : public EtatCellule {
public:
    /// Renvoie l'unique obstacle vivant.
    static const EtatObstacle& vivant();
    /// Renvoie l'unique obstacle mort.
    static const EtatObstacle& mort();
    /// Vrai pour l'obstacle vivant, faux pour l'obstacle mort.
    bool estVivante() const override;
    /// Toujours vrai.
    bool estObstacle() const override;
    /// Renvoie toujours le même état : un obstacle ne bouge pas.
    const EtatCellule& suivant(const Regle& regle, int voisinesVivantes) const override;
    /// 3 pour l'obstacle vivant, 2 pour l'obstacle mort.
    int code() const override;

private:
    explicit EtatObstacle(bool vivanteFixe);
    const bool vivanteFixe;  // vrai = obstacle vivant, faux = obstacle mort
};

}  // namespace jdv::metier

#endif
