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

	for (int i = 0; i < PN; i++)
		grid[i] = i;
}

void render_grid(void)
{
	for (size_t j = top; j < bot; j++)
		for (size_t i = left; i < right; i++)
			vga[i + j * SCREEN_WIDTH] = 0;

	for (int r = 0; r < GH; r++) {
	for (int c = 0; c < GH; c++) {
	}
	}
}
