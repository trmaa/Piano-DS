#pragma once

#include "eng.h"

#define PN 7

enum piece { T, L, J, N, S, O, I, VOID };

/*
 * Piece:
 * 	rotation 0: { off0, off1, off2, off3 },
 * 	rotation 1: { off0, off1, off2, off3 },
 * 	...
 */
typedef struct i3 piece_t[4][4];

extern col_t pcol[PN + 1];
extern piece_t ptype[PN];
