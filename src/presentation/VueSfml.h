// VueSfml.h
// La fenêtre SFML : elle dessine la grille et transforme le clavier et la souris en actions.
//
// C'est l'exemple de code SFML fourni, réécrit en orienté objet : plus de variables
// globales, la taille vient de la grille chargée, et l'affichage ne modifie jamais le jeu.
#ifndef JDV_PRESENTATION_VUE_SFML_H
#define JDV_PRESENTATION_VUE_SFML_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "metier/Grille.h"

namespace jdv::presentation {

/// Ce que l'utilisateur demande, quelle que soit la touche utilisée.
enum class Action { Pause, Accelerer, Ralentir, MotifSuivant, PoserMotif, Pas };

/// Vue graphique de la grille.
class VueSfml {
public:
    /// Côté maximal de la fenêtre, en pixels.
    static constexpr float TAILLE_FENETRE_MAX = 800.f;

    /// Ouvre une fenêtre adaptée à la taille de la grille.
    VueSfml(int lignes, int colonnes);

    /// Vrai tant que l'utilisateur n'a pas fermé la fenêtre.
    bool estOuverte() const;
    /// Lit les événements en attente ; ferme la fenêtre si l'utilisateur le demande.
    std::vector<Action> lireActions();
    /// Dessine toute la grille et met à jour le titre de la fenêtre.
    void afficher(const metier::Grille& grille, const std::string& titre);
    /// Case de la grille sous la souris ; faux si la souris est hors de la fenêtre.
    bool celluleSouris(int& ligne, int& colonne) const;

private:
    float tailleCellule;      // côté d'une case, en pixels
    sf::RenderWindow fenetre;
    sf::VertexArray carres;   // tous les carrés sont dessinés en une seule fois (plus rapide)

    void remplir(const metier::Grille& grille);
    void ajouterCarre(int ligne, int colonne, sf::Color couleur);
    static float calculerTaille(int lignes, int colonnes);
    static bool traduire(const sf::Event& evenement, Action& action);
    static bool traduireTouche(sf::Keyboard::Key touche, Action& action);
    // Ferme la fenêtre si l'utilisateur clique sur la croix ou appuie sur Échap.
    void fermerSiDemande(const sf::Event& evenement);
    static sf::Color couleur(const metier::EtatCellule& etat);
};

}  // namespace jdv::presentation

#endif
