# 2048 en C

Le jeu **2048** jouable dans le terminal, écrit en C (projet libre C).

On fusionne des tuiles de même valeur en les faisant glisser dans les quatre
directions. Chaque fusion additionne les deux tuiles. Objectif : atteindre la
tuile **2048**. La partie est perdue quand plus aucun mouvement n'est possible.

## Compilation

```bash
make
```

## Lancer

```bash
./2048
```

## Commandes

- Déplacements : `z` `q` `s` `d` (AZERTY), ou `w` `a` `s` `d`, ou les flèches.
- Quitter : `x`.

## Structure du code

- `grid.h` / `grid.c` — la **logique du plateau**, indépendante de l'affichage :
  - `grid_init` : vide la grille.
  - `grid_spawn` : fait apparaître une tuile (2, ou 4 une fois sur dix) sur une
    case vide tirée au hasard.
  - `grid_move` : applique un mouvement dans une direction ; renvoie 1 si la
    grille a changé et met à jour le score.
  - `grid_has_won` / `grid_can_move` : conditions de victoire et de défaite.
  - `slide_line` (interne) : compacte puis fusionne **une seule ligne** vers la
    gauche. Les quatre directions se ramènent à ce cas en lisant la ligne ou la
    colonne dans le bon ordre.
- `main.c` — la **boucle de jeu** : passe le terminal en mode brut (`termios`)
  pour lire une touche sans Entrée, affiche la grille, lit la touche, joue le
  coup, fait apparaître une tuile, puis teste victoire/défaite.

## Idée clé

Toute la difficulté d'un mouvement se résume à **« glisser et fusionner une
ligne vers la gauche »** (`slide_line`). Un déplacement à droite, c'est la même
chose sur la ligne lue à l'envers ; vers le haut/bas, c'est la même chose sur
les colonnes. On n'écrit donc la logique de fusion **qu'une seule fois**.
