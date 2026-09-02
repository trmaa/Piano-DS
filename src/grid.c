#include "game.h"
#include "grid.h"
#include "pieces.h"

static const size_t top = (SCREEN_HEIGHT - CS * GH) / 2;
static const size_t bot = top + CS * GH;
static const size_t left = (SCREEN_WIDTH - CS * GW) / 2;
static const size_t right = left + CS * GW;

enum piece grid[GL];

void clear_grid(void)
{
	for (int i = 0; i < GL; i++)
		grid[i] = VOID;
}

static void
fill_cell(int c, int r)
{
	col_t col = pcol[grid[c + r * GW]];

	size_t t = top + CS * r;
	size_t b = t + CS;
	size_t l = left + CS * c;
	size_t s = l + CS;

	for (size_t j = t; j < b; j++)
		for (size_t i = l; i < s; i++)
			vga[i + j * SCREEN_WIDTH] = col;
}

void render_grid(void)
{
	for (size_t j = top; j < bot; j++)
		for (size_t i = left; i < right; i++)
			vga[i + j * SCREEN_WIDTH] = 0;

	for (int r = 0; r < GH; r++)
		for (int c = 0; c < GW; c++)
			if (grid[c + r * GW] != VOID)
				fill_cell(c, r);
}

void scroll_grid(void)
{
	bool cleared;

	do {
		cleared = false;

		for (int r = 0; r < GH; r++) {
			bool full = true;

			for (int c = 0; c < GW; c++)
				if (grid[c + r * GW] == VOID) {
					full = false;
					break;
				}

			if (full) {
				score += 100;
				cleared = true;

				for (int c = 0; c < GW; c++)
					grid[c + r * GW] = VOID;

				for (int i = r - 1; i >= 0; i--)
					for (int c = 0; c < GW; c++)
						grid[c + (i + 1) * GW] = grid[c + i * GW];

				r--;
			}
		}
	} while (cleared);
}
