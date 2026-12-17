# Projet Snake

## Organisation du code

```
snake/
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp         Menu, initialisation et boucle de jeu
    ├── jeu.hpp / .cpp   Structures et logique du jeu
    ├── plateau.hpp / .cpp définition du plateau et initialisation + nourriture
    ├── snake.hpp / .cpp   définition et initialisation
    ├── amélioration.hpp / .cpp 2 versions d'amélioration (ennemi)
    └── position.hpp
```


### Structures

| Structure | Rôle |
|---|---|
| `position` | Coordonnées `x` (colonne) et `y` (ligne) d'une case |
| `plateau` | Dimensions `width` et `height`. Les murs sont la bordure du plateau. |
| `snake` | `body` (corps), `tete`, `direction` (enum `directions`) et `score` |
| `ennemi` | Position `pos` et état `actif` (il n'apparaît qu'à partir d'un certain score) |

### Fonctions principales

- `mouvement_snake` : avance le serpent d'une case. S'il atteint la nourriture, il grandit (la queue n'est pas retirée), le score augmente et une nouvelle nourriture apparaît. Renvoie `false` si le serpent est mort (mur ou corps touché). (+ partie de l'amélioration : renvoie false si le snake touche l'ennemi)
- `changer_direction` : lit les touches sans bloquer la boucle et interdit le demi-tour.
- `sur_le_plateau` et `snake_ne_se_heurte_pas` : détection des collisions avec le mur et avec le corps.
- `nourriture_aleatoire` : choisit une case libre (ni mur, ni serpent).
- `afficher_ennemi`, `deplacer_ennemi_aleatoire`, `deplacer_ennemi_poursuite`, : gestion de l'ennemi.
- `choisir_plateau`  : menu de démarrage avec validation de la saisie.


## Un ennemi (style Pac-Man)

Un ennemi `A` ,  Il se déplace une frame sur deux dans le cas où il se déplace en poursuivant le serpent, donc plus lentement que le serpent. Si il se déplace de manière aléatoire, alors il va a la même vitesse que le serpent. Si l'ennemi touche la tête ou le corps du serpent, la partie est perdue.

Deux comportements au choix dans le menu :

- **Aléatoire** : à chaque déplacement, l'ennemi choisit au hasard une case voisine située sur le plateau.
- **Poursuite** : l'ennemi se rapproche toujours de la tête du serpent, en avançant sur l'axe où l'écart est le plus grand. 

## problèmes rencontrés et solutions

| Problème | Cause | Solution |
|---|---|---|
| Le serpent restait immobile | `mouvement_snake` recevait le serpent **par valeur** : seule une copie était modifiée | Passage par référence (`snake&`) |
| Le jeu s'arrêtait aussitôt, serpent collé au mur | Une boucle `while (running)` imbriquée tournait sans pause, donc le serpent atteignait le mur en quelques microsecondes | Suppression de la boucle intérieure, une seule boucle de jeu avec `sleep_for` |
| La dernière ligne du plateau n'apparaissait pas | `std::cout` est bufferisé et la ligne n'était pas affichée avant l'effacement suivant | `std::flush` en fin de frame |
| Le serpent s'affichait au mauvais endroit | Décalage vertical codé en dur (`+ 3`) qui ne correspondait plus au nombre de lignes de texte au-dessus du plateau | Constantes de décalage, puis redessin complet par `draw` |
| Erreurs de compilation en incluant `structures.cpp` | On ne doit pas inclure un `.cpp` : les fonctions étaient définies plusieurs fois | Séparation en `.hpp` (déclarations) et `.cpp` (définitions), avec `#pragma once`, et ajout des `.cpp` dans `CMakeLists.txt` |
| Demi-tour possible et mort immédiate | Deux touches dans la même frame contournaient la vérification | Comparaison avec la direction du début de frame |


ps : Parfois l'ennemi avait un comportement bizarre (se téléportait ou allait sur les murs), il me semble que ce n'est pas un problème de mon code puisque que en recompilant après avoir agrandi le terminal, il n'y avait plus de problèmes... 