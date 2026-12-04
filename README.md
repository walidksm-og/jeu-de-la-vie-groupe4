# Jeu de la vie — projet POO en C++ (CESI, CPI A2 Informatique)

Implémentation orientée objet de l'automate cellulaire de John Conway, avec un **mode console**
(résultats écrits dans des fichiers) et un **mode graphique** (fenêtre SFML animée).

Groupe 4 : Amine Tial, Noah Biais, Walid Kasmi.

## 1. Installation (Ubuntu / Linux Mint)

```bash
sudo apt-get install g++ make libsfml-dev
make            # compile jeu_de_la_vie et tests_unitaires, sans aucun avertissement
make test       # lance les 24 tests unitaires
make tsan       # relance les tests avec ThreadSanitizer (calcul parallèle)
```

### Dans VS Code

Le dossier `.vscode/` contient la configuration du projet (extension C/C++ de Microsoft) :

- `Ctrl+Shift+B` lance `make` (les erreurs de compilation s'affichent dans l'onglet Problèmes) ;
- `F5` compile puis lance le programme dans le débogueur gdb (points d'arrêt, variables, pile d'appels) ;
- IntelliSense sait où sont les en-têtes (`src/` et `tests/`) : complétion et navigation entre les fichiers.

## 2. Utilisation

```bash
./jeu_de_la_vie <fichier> [options]
```

| Option | Rôle | Défaut |
|---|---|---|
| `--console` | mode console : affiche et enregistre chaque itération | mode graphique |
| `--iterations N` | nombre maximal d'itérations | 100 |
| `--delai MS` | durée entre deux itérations (mode graphique) | 200 ms |
| `--torique` | grille torique : les bords opposés sont voisins | bords fermés |
| `--threads N` | nombre de threads pour calculer une itération | un par cœur |
| `--aide` | affiche l'aide | |

Exemples :

```bash
./jeu_de_la_vie exemples/enonce.txt --console --iterations 10   # résultats dans enonce_out/
./jeu_de_la_vie exemples/canon_gosper.txt                       # fenêtre graphique
./jeu_de_la_vie exemples/aleatoire_80x80.txt --torique --delai 50
./jeu_de_la_vie exemples/obstacles.txt
```

L'exécution s'arrête quand l'automate n'évolue plus ou quand le nombre maximal d'itérations est atteint.

Le calcul de chaque itération est réparti sur plusieurs threads (un par cœur du processeur par
défaut) : la grille est découpée en bandes de lignes, calculées en même temps. `--threads 1`
désactive le parallélisme.

### Mode console

Chaque itération est affichée (`#` vivant, `.` mort, `@` obstacle vivant, `x` obstacle mort ;
au-delà de 80 colonnes, seul le nombre de cellules vivantes est affiché) et enregistrée dans
`<nom_du_fichier_d_entree>_out/iteration_<n>.txt`, au même format que le fichier d'entrée.
Le dossier est créé dans le dossier courant (exemple : `exemples/enonce.txt` → `enonce_out/`).

### Mode graphique : commandes

| Touche | Action |
|---|---|
| Espace | pause / reprise |
| Flèche haut / bas | accélère / ralentit (le délai est divisé ou multiplié par 2) |
| Flèche droite | une seule itération (pratique en pause) |
| M | choisit le motif suivant : planeur, clignotant, bloc, vaisseau |
| Clic gauche ou Entrée | pose le motif choisi sous la souris |
| Échap ou croix | quitte |

Le titre de la fenêtre affiche l'itération, le délai, le motif choisi, et « STABLE » ou « PAUSE ».

## 3. Format des fichiers

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Première ligne : nombre de lignes puis de colonnes (de 1 à 1000). Ensuite, une rangée par ligne :
`0` mort, `1` vivant, et pour l'extension obstacles, `2` obstacle mort et `3` obstacle vivant.
Un fichier incorrect est refusé avec un message qui indique la rangée et la colonne fautives
(exemples dans `exemples/erreurs/`).

## 4. Organisation du code (trois couches)

```text
src/presentation/   interface : options, mode console, mode graphique SFML (VueSfml)
src/metier/         logique du jeu : Jeu, Grille, GrilleTorique, Cellule, EtatCellule, Regle, Motif,
                    CalculParallele
src/donnees/        fichiers : FichierGrille (lecture/écriture), DossierSortie (<nom>_out)
tests/              tests unitaires (sans bibliothèque externe)
exemples/           grilles de démonstration et fichiers incorrects
docs/               documentation développeur et sources des diagrammes UML (docs/diagrammes/)
```

La documentation développeur (classes, ajout d'une règle, tests) est dans
[docs/DEVELOPPEUR.md](docs/DEVELOPPEUR.md). Les en-têtes `.h` sont commentés au format Doxygen
(`doxygen Doxyfile` génère une documentation HTML dans `docs/html/`).
