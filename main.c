#include "grid.h"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

static struct termios orig_termios;

static void
disable_raw(void)
{
	tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

static void
enable_raw(void)
{
	struct termios raw;

	if (tcgetattr(STDIN_FILENO, &orig_termios) != 0)
		return;
	raw = orig_termios;
	raw.c_lflag &= ~((unsigned int)(ICANON | ECHO));
	tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

static int
read_key(void)
{
	unsigned char c;

	if (read(STDIN_FILENO, &c, 1) != 1)
		return -1;
	return c;
}

static void
render(Grid g, int score)
{
	int i;
	int j;

	printf("\033[2J\033[H");
	printf("  2048        score: %d\n\n", score);
	for (i = 0; i < SIZE; i++) {
		for (j = 0; j < SIZE; j++) {
			if (g[i][j] == 0)
				printf("%6s", ".");
			else
				printf("%6d", g[i][j]);
		}
		printf("\n\n");
	}
	printf("  deplacements : z/q/s/d (ou w/a/s/d, ou fleches)\n");
	printf("  quitter : x\n");
}

static char
key_to_dir(int key)
{
	if (key == 'w' || key == 'z')
		return 'w';
	if (key == 'a' || key == 'q')
		return 'a';
	if (key == 's')
		return 's';
	if (key == 'd')
		return 'd';
	if (key == 27) {
		read_key();
		switch (read_key()) {
		case 'A':
			return 'w';
		case 'B':
			return 's';
		case 'C':
			return 'd';
		case 'D':
			return 'a';
		}
	}
	return 0;
}

int
main(void)
{
	Grid g;
	int score;
	int key;
	char dir;
	int won;

	score = 0;
	won = 0;
	srand((unsigned int)time(NULL));
	grid_init(g);
	grid_spawn(g);
	grid_spawn(g);
	enable_raw();
	render(g, score);
	while (1) {
		key = read_key();
		if (key == 'x' || key == -1)
			break;
		dir = key_to_dir(key);
		if (dir == 0)
			continue;
		if (grid_move(g, dir, &score)) {
			grid_spawn(g);
			render(g, score);
			if (!won && grid_has_won(g)) {
				printf("  Gagne ! 2048 atteint. Continue, ou x pour quitter.\n");
				won = 1;
			}
			if (!grid_can_move(g)) {
				printf("  Perdu ! Score final : %d\n", score);
				break;
			}
		}
	}
	disable_raw();
	return 0;
}
