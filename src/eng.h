#pragma once

#include <nds.h>

struct i3 {
	size_t x, y;
};

typedef uint16_t col_t;
typedef uint32_t kbuf_t;

extern col_t *vga;
extern size_t vga_len;
extern kbuf_t keys;
extern int tick;
