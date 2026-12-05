#ifndef GRID_H
#define GRID_H

#define SIZE 4

typedef int Grid[SIZE][SIZE];

void grid_init(Grid g);
int grid_spawn(Grid g);
int grid_move(Grid g, char dir, int *score);
int grid_has_won(Grid g);
int grid_can_move(Grid g);

#endif
