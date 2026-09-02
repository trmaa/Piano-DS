#include "eng.h"
#include "grid.h"
#include "pieces.h"

#define GAME_TICK_LEN 50

static int score = 0;

void setup(void)
{
	clear_grid();
}

void loop(void)
{
	iprintf("\x1b[1;1Hscore:\x1b[2;1H%06d", score);

	if (tick % GAME_TICK_LEN == 0) {
		score++;
	}

	put_piece(T, (tick / 50) % 4, 1, 1);

	render_grid();

	remove_piece(T, (tick / 50) % 4, 1, 1);
}
