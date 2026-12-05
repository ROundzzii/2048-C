#include "grid.h"
#include <stdlib.h>

void
grid_init(Grid g)
{
	int i;
	int j;

	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++)
			g[i][j] = 0;
}

int
grid_spawn(Grid g)
{
	int empty[SIZE * SIZE][2];
	int count;
	int i;
	int j;
	int k;

	count = 0;
	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++)
			if (g[i][j] == 0) {
				empty[count][0] = i;
				empty[count][1] = j;
				count++;
			}
	if (count == 0)
		return 0;
	k = rand() % count;
	g[empty[k][0]][empty[k][1]] = (rand() % 10 == 0) ? 4 : 2;
	return 1;
}

static int
slide_line(int line[SIZE], int *score)
{
	int tmp[SIZE];
	int n;
	int i;
	int j;
	int changed;

	n = 0;
	for (i = 0; i < SIZE; i++)
		if (line[i] != 0)
			tmp[n++] = line[i];
	for (i = n; i < SIZE; i++)
		tmp[i] = 0;
	for (i = 0; i < SIZE - 1; i++) {
		if (tmp[i] != 0 && tmp[i] == tmp[i + 1]) {
			tmp[i] = tmp[i] * 2;
			*score += tmp[i];
			for (j = i + 1; j < SIZE - 1; j++)
				tmp[j] = tmp[j + 1];
			tmp[SIZE - 1] = 0;
		}
	}
	changed = 0;
	for (i = 0; i < SIZE; i++) {
		if (line[i] != tmp[i])
			changed = 1;
		line[i] = tmp[i];
	}
	return changed;
}

int
grid_move(Grid g, char dir, int *score)
{
	int line[SIZE];
	int i;
	int j;
	int changed;

	changed = 0;
	if (dir == 'a' || dir == 'd') {
		for (i = 0; i < SIZE; i++) {
			for (j = 0; j < SIZE; j++)
				line[j] = (dir == 'a') ? g[i][j] : g[i][SIZE - 1 - j];
			if (slide_line(line, score))
				changed = 1;
			for (j = 0; j < SIZE; j++) {
				if (dir == 'a')
					g[i][j] = line[j];
				else
					g[i][SIZE - 1 - j] = line[j];
			}
		}
	} else if (dir == 'w' || dir == 's') {
		for (j = 0; j < SIZE; j++) {
			for (i = 0; i < SIZE; i++)
				line[i] = (dir == 'w') ? g[i][j] : g[SIZE - 1 - i][j];
			if (slide_line(line, score))
				changed = 1;
			for (i = 0; i < SIZE; i++) {
				if (dir == 'w')
					g[i][j] = line[i];
				else
					g[SIZE - 1 - i][j] = line[i];
			}
		}
	}
	return changed;
}

int
grid_has_won(Grid g)
{
	int i;
	int j;

	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++)
			if (g[i][j] >= 2048)
				return 1;
	return 0;
}

int
grid_can_move(Grid g)
{
	int i;
	int j;

	for (i = 0; i < SIZE; i++)
		for (j = 0; j < SIZE; j++) {
			if (g[i][j] == 0)
				return 1;
			if (j + 1 < SIZE && g[i][j] == g[i][j + 1])
				return 1;
			if (i + 1 < SIZE && g[i][j] == g[i + 1][j])
				return 1;
		}
	return 0;
}
