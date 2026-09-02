#include <nds.h>
#include <stdbool.h>
#include "eng.h"
#include "grid.h"
#include "pieces.h"

int game_tick_len = 50;

#define rm_piece() remove_piece(piece.id, piece.rot, piece.x, piece.y)
#define pt_piece() \
	do { \
		put_piece(piece.id, piece.rot, piece.x, piece.y); \
		render_grid(); \
	} while (0)

int score = 0;

static struct {
	enum piece id;
	size_t x, y;
	int rot;
} piece;

static bool
impossible_piece()
{
	int x, y;
	for (int i = 0; i < 4; i++) {
		struct i3 off = ptype[piece.id][piece.rot][i];
		x = piece.x + off.x;
		y = piece.y + off.y;

		if (x >= GW || x < 0 || y >= GH)
			return true;

		if (grid[x + y * GW] != VOID)
			return true;
	}

	return false;
}

static bool
piece_ended()
{
	int x, y;
	for (int i = 0; i < 4; i++) {
		struct i3 off = ptype[piece.id][piece.rot][i];
		x = piece.x + off.x;
		y = piece.y + off.y;

		if (y >= GH)
			return true;

		if (grid[x + y * GW] != VOID)
			return true;
	}

	return false;
}

void setup(void)
{
	clear_grid();
	piece.id = VOID;
}

void loop(void)
{
	iprintf("\x1b[1;1Hscore:\x1b[2;1H%06d", score);

	if (tick % game_tick_len == 0) {
		if (game_tick_len > 32)
			game_tick_len--;

		score++;

		scroll_grid();

		if (piece.id == VOID) {
			piece.id = rnd(PN);
			piece.x = GW / 2 - 2;
			piece.y = 2;
			piece.rot = 0;
		}

		rm_piece();
		piece.y++;

		if (piece_ended()) {
			piece.y--;
			pt_piece();

			piece.id = VOID;
			return;
		}

		pt_piece();
		rm_piece();
	}

	if (keys & KEY_UP) {
		rm_piece();
		piece.rot = (piece.rot + 1) % 4;
		if (impossible_piece())
			piece.rot = (piece.rot - 1) % 4;
		pt_piece();
		rm_piece();
	}

	if (keys & KEY_DOWN) {
		rm_piece();
		piece.y++;
		if (impossible_piece())
			piece.y--;
		pt_piece();
		rm_piece();
	}

	if (keys & KEY_RIGHT) {
		rm_piece();
		piece.x++;
		if (impossible_piece())
			piece.x--;
		pt_piece();
		rm_piece();
	}

	if (keys & KEY_LEFT) {
		rm_piece();
		piece.x--;
		if (impossible_piece())
			piece.x++;
		pt_piece();
		rm_piece();
	}
}
