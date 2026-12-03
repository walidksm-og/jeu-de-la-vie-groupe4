#include "presentation/VueSfml.h"

#include <algorithm>
#include <map>

namespace jdv::presentation {

// Ouvre la fenêtre : largeur = colonnes x taille d'une case, hauteur = lignes x taille d'une case.
// static_cast<unsigned> convertit le nombre à virgule en entier positif, comme SFML le demande.
VueSfml::VueSfml(int lignes, int colonnes)
    : tailleCellule(calculerTaille(lignes, colonnes)),
      fenetre(sf::VideoMode(static_cast<unsigned>(colonnes * tailleCellule),
                            static_cast<unsigned>(lignes * tailleCellule)),
              "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close),
      carres(sf::Quads) {
    fenetre.setFramerateLimit(60);  // 60 images par seconde au maximum
}

bool VueSfml::estOuverte() const {
    return fenetre.isOpen();
}

// Lit tous les événements (touche, clic, fermeture) arrivés depuis la dernière image
// et garde ceux qui correspondent à une action du jeu.
std::vector<Action> VueSfml::lireActions() {
    std::vector<Action> actions;
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        Action action = Action::Pause;  // valeur de départ, remplacée par traduire()
        if (traduire(evenement, action)) {
            actions.push_back(action);
        }
        fermerSiDemande(evenement);
    }
    return actions;
}

// Dessine une image : on efface la fenêtre, on dessine les carrés, puis on affiche le tout.
void VueSfml::afficher(const metier::Grille& grille, const std::string& titre) {
    remplir(grille);
    fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));  // garde les accents
    fenetre.clear(sf::Color(25, 25, 35));  // fond gris très foncé
    fenetre.draw(carres);
    fenetre.display();
}

// Position de la souris en pixels, divisée par la taille d'une case = numéro de la case.
bool VueSfml::celluleSouris(int& ligne, int& colonne) const {
    sf::Vector2i souris = sf::Mouse::getPosition(fenetre);
    ligne = static_cast<int>(static_cast<float>(souris.y) / tailleCellule);
    colonne = static_cast<int>(static_cast<float>(souris.x) / tailleCellule);
    return souris.x >= 0 && souris.y >= 0;
}

// Prépare un carré coloré pour chaque cellule vivante ou obstacle (les mortes restent noires).
void VueSfml::remplir(const metier::Grille& grille) {
    carres.clear();
    for (int l = 0; l < grille.getLignes(); ++l) {
        for (int c = 0; c < grille.getColonnes(); ++c) {
            const metier::EtatCellule& etat = grille.cellule(l, c).getEtat();
            if (etat.estVivante() || etat.estObstacle()) {
                ajouterCarre(l, c, couleur(etat));
            }
        }
    }
}

// Un carré = ses 4 coins (haut-gauche, haut-droit, bas-droit, bas-gauche).
// Le carré est un peu plus petit que la case : l'écart de 1 pixel dessine le quadrillage.
void VueSfml::ajouterCarre(int ligne, int colonne, sf::Color teinte) {
    float x = static_cast<float>(colonne) * tailleCellule;
    float y = static_cast<float>(ligne) * tailleCellule;
    float cote = std::max(1.f, tailleCellule - 1.f);
    carres.append(sf::Vertex(sf::Vector2f(x, y), teinte));
    carres.append(sf::Vertex(sf::Vector2f(x + cote, y), teinte));
    carres.append(sf::Vertex(sf::Vector2f(x + cote, y + cote), teinte));
    carres.append(sf::Vertex(sf::Vector2f(x, y + cote), teinte));
}

// Taille d'une case pour que la fenêtre fasse 800 pixels au plus.
// std::clamp la garde entre 1 et 40 pixels.
float VueSfml::calculerTaille(int lignes, int colonnes) {
    float taille = TAILLE_FENETRE_MAX / static_cast<float>(std::max(lignes, colonnes));
    return std::clamp(taille, 1.f, 40.f);
}

// Un clic de souris pose le motif ; une touche du clavier est traduite par traduireTouche().
bool VueSfml::traduire(const sf::Event& evenement, Action& action) {
    if (evenement.type == sf::Event::MouseButtonPressed) {
        action = Action::PoserMotif;
        return true;
    }
    if (evenement.type == sf::Event::KeyPressed) {
        return traduireTouche(evenement.key.code, action);
    }
    return false;  // autre événement : pas d'action
}

// Cherche l'action de la touche dans une table (std::map) : touche -> action.
// Espace : pause, flèches haut et bas : vitesse, M : motif suivant, Entrée : poser le motif,
// flèche de droite : une seule itération. Renvoie faux pour une touche qui ne sert à rien.
bool VueSfml::traduireTouche(sf::Keyboard::Key touche, Action& action) {
    static const std::map<sf::Keyboard::Key, Action> touches = {
        {sf::Keyboard::Space, Action::Pause},     {sf::Keyboard::Up, Action::Accelerer},
        {sf::Keyboard::Down, Action::Ralentir},   {sf::Keyboard::M, Action::MotifSuivant},
        {sf::Keyboard::Enter, Action::PoserMotif}, {sf::Keyboard::Right, Action::Pas}};
    if (touches.count(touche) == 0) {
        return false;  // la touche n'est pas dans la table
    }
    action = touches.at(touche);  // at() donne l'action rangée pour cette touche
    return true;
}

void VueSfml::fermerSiDemande(const sf::Event& evenement) {
    bool echap = evenement.type == sf::Event::KeyPressed && evenement.key.code == sf::Keyboard::Escape;
    if (evenement.type == sf::Event::Closed || echap) {
        fenetre.close();
    }
}

// Couleurs : vert pour une cellule vivante, orange pour un obstacle vivant,
// rouge foncé pour un obstacle mort. Les 3 nombres sont le rouge, le vert et le bleu (0 à 255).
sf::Color VueSfml::couleur(const metier::EtatCellule& etat) {
    if (etat.estObstacle() && etat.estVivante()) {
        return sf::Color(255, 170, 0);
    }
    if (etat.estObstacle()) {
        return sf::Color(150, 50, 50);
    }
    return sf::Color(120, 230, 140);
}

}  // namespace jdv::presentation
