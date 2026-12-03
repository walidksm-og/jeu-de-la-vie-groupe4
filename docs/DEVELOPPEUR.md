# Documentation développeur

## Architecture en trois couches

| Couche | Dossier | Rôle | Dépend de |
|---|---|---|---|
| Présentation | `src/presentation/` | lit les options, affiche (console ou SFML), traduit le clavier en actions | métier, données |
| Métier | `src/metier/` | règles du jeu de la vie, grille, cellules, états | rien (C++ standard) |
| Données | `src/donnees/` | lecture et écriture des fichiers de grille | métier |

La couche métier ne connaît ni SFML ni les fichiers : on peut la tester seule (c'est ce que fait
`tests_unitaires`, compilé sans SFML) et changer d'interface sans la modifier.

## Classes principales

| Classe | Responsabilité unique |
|---|---|
| `Jeu` | possède la grille et la règle, compte les itérations, détecte la fin |
| `Grille` | stocke les cellules, compte les voisines, fait évoluer toutes les cellules en même temps |
| `GrilleTorique` | redéfinit `normaliser()` : les bords opposés sont reliés |
| `Cellule` | connaît son état actuel et son prochain état (calcul en deux temps) |
| `EtatCellule` et ses filles `EtatVivant`, `EtatMort`, `EtatObstacle` | calculent l'état suivant (patron État) |
| `Regle` et ses filles `RegleConway`, `RegleHighLife` | décident des naissances et des survies (patron Stratégie) |
| `Motif` | constructions pré-programmées (planeur, clignotant, bloc, vaisseau) |
| `FichierGrille` | lit et écrit le format de l'énoncé, signale les erreurs (`ErreurFichier`) |
| `DossierSortie` | crée `<nom>_out/` et y enregistre une grille par itération |
| `Options` | lit la ligne de commande |
| `Application` | crée le jeu et le mode, puis lance le mode |
| `Mode`, `ModeConsole`, `ModeGraphique` | les deux façons de faire tourner la simulation |
| `VueSfml` | fenêtre SFML : dessin de la grille, lecture du clavier et de la souris |

## Pourquoi deux temps (préparer puis appliquer) ?

Toutes les cellules doivent passer de l'itération t à t+1 **en même temps**. Si une cellule changeait
d'état tout de suite, ses voisines calculées après elle verraient déjà l'état t+1. `Grille::evoluer()`
appelle donc d'abord `preparer()` sur toutes les cellules (calcul à partir de la grille t), puis
`appliquer()` sur toutes (passage à t+1).

## Ajouter une nouvelle règle

1. Créer une classe fille de `Regle` dans `src/metier/Regle.h` et `Regle.cpp` :
   redéfinir `naissance()`, `survie()` et `nom()`.
2. L'ajouter dans `Regle::creer()` avec son nom pour l'option `--regle`.
3. Ajouter un test dans `tests/TestsRegles.cpp`.

Aucune autre classe n'est modifiée : `Jeu`, `Grille` et les états ne connaissent que `Regle`.

## Ajouter un état de cellule

Créer une classe fille de `EtatCellule` qui redéfinit `estVivante()`, `suivant()` et `code()`,
puis l'ajouter dans `EtatCellule::depuisCode()` pour qu'elle puisse être lue dans un fichier.

## Mémoire

- Les états sont des instances uniques **statiques** (une par état, partagées par toutes les cellules) :
  les cellules ne stockent qu'un pointeur constant, qu'elles ne libèrent jamais.
- Les cellules sont dans un `std::vector` (tableau dynamique contigu, libéré automatiquement).
- La grille, la règle et le mode sont créés dynamiquement et possédés par des `std::unique_ptr` :
  aucun `new` ni `delete` dans le code, donc aucune fuite (vérifié avec Valgrind).

## Tests

`make test` compile et lance `tests_unitaires` (50 vérifications, trois suites qui héritent de
`SuiteDeTests`). La fonction demandée par l'énoncé est
`SuiteDeTests::verifierGrille(jeu, grilleAttendue, nombreIterations)`. Les fichiers de référence
sont dans `tests/donnees/` ; lancer les tests depuis la racine du projet.

## Travail en groupe avec Git

- Branche `main` toujours compilable ; une branche par fonctionnalité (`git switch -c ma-fonction`).
- Avant de pousser : `make && make test` doivent réussir sans avertissement.
- Fusion par pull request ou `git merge`, après relecture par un autre membre du groupe.
