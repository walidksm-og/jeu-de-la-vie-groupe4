# Diagrammes UML

Sources des diagrammes UML du dossier de conception, écrites en Mermaid (fichiers `.mmd`).
Elles sont versionnées avec le code : quand une classe change, on modifie le diagramme dans le
même commit.

| Fichier | Diagramme |
|---|---|
| `classes_complet.mmd` | diagramme de classes complet (toutes les classes du programme) |
| `classes_ensemble.mmd` | vue d'ensemble des classes, coloriées par couche |
| `classes_metier.mmd` | le jeu, la grille, les cellules et le calcul parallèle |
| `classes_etats_regles.mmd` | les états d'une cellule et la règle |
| `classes_presentation_console.mmd` | application, options et mode console |
| `classes_presentation_graphique.mmd` | mode graphique et vue SFML |
| `classes_donnees.mmd` | lecture et écriture des fichiers |
| `activite_programme.mmd`, `activite_lecture.mmd` | diagrammes d'activité |
| `sequence_console.mmd`, `sequence_iteration.mmd` | diagrammes de séquence |

Pour les voir : coller le contenu d'un fichier sur https://mermaid.live, ou le convertir en image
avec mermaid-cli : `mmdc -i classes_complet.mmd -o classes_complet.png`.
