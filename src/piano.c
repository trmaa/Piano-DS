/*
 * piano.nds (Piano DS)
 *
 * - Is a recorder too bulky for you???
 * - Play music on your DS!!!
 *
 * Controls:
 *	Start	-> Prior scale.
 *	Select	-> Next scale.
 *	L	-> Accidental note (if possible: sharpens, if not: flattens).
 *	R	-> Octave.
 *	Left	-> C.
 *	Down	-> D.
 *	Up	-> E.
 *	Right	-> F.
 *	Y	-> G.
 *	A	-> A.
 *	B	-> B.
 *	X	-> Upper C.
 *
 * They are made this way so that it's easyer to play thirds.
 *
 * Play up to four notes at the same time!
 *
 * Copyright (C) Pablo T. Marin
 * License: GPL 2.0
 */
#include <nds.h>
#include "eng.h"

// (enum note_type[7]) -> scale_t
typedef char * scale_t;
typedef uint16_t freq_t;

enum note_type {
	NATURAL = 'n',
	SHARP = 's',
	FLAT = 'f',
	SKIP = 'o'
};

enum key_type {
	LEFT_KEY = 'l',
	RIGHT_KEY = 'r',
	MIDDLE_KEY = 'm',
	ACCIDENTAL_KEY = 'a'
};

uint32_t keyb = 0;

#define scales_len 4

char *scale_names[] = {
	"1. G major / E minor.",
	"2. D major / B minor.",
	"3. C major / A minor.",
	"4. F major / D minor."
};

scale_t scales[] = {
	"nononsononon",
	"sononsononon",
	"nononnononon",
	"nononnononof"
};

// enum key_type[12]
char *key_types = "lamarlamamar";

scale_t scale;

freq_t notes[] = {
	262, 277, 294, 311,
	330, 349, 370, 392,
	415, 440, 466, 494,
	523, 554, 587, 622,
	659, 698, 740, 784,
	831, 880, 932, 988,
	1046, 1108
};

void
loop(void)
{
	handle_ui();
	handle_music();
}

void
setup(void)
{
	draw_menu();
}

void
handle_music(void)
{
	uint32_t buf = 0;
	uint32_t out = 0;

	buf |= (!!(keys & KEY_LEFT)) << 0;
	buf |= (!!(keys & KEY_DOWN)) << 2;
	buf |= (!!(keys & KEY_UP)) << 4;
	buf |= (!!(keys & KEY_RIGHT)) << 5;
	buf |= (!!(keys & KEY_Y)) << 7;
	buf |= (!!(keys & KEY_A)) << 9;
	buf |= (!!(keys & KEY_B)) << 11;
	buf |= (!!(keys & KEY_X)) << 12;

	for (int i = 0; i <= 12; i++) {
		uint32_t brush = buf & (1 << i);

		if (!brush)
			continue;

		switch (scale[i % 12]) {
		case SHARP:
			if (keys & KEY_L)
				out |= brush;
			else
				out |= brush << 1;
			break;
		case FLAT:
			if (keys & KEY_L)
				out |= brush;
			else
				out |= brush >> 1;
			break;
		case NATURAL:
			if (keys & KEY_L) {
				if (i != 4 && i != 11)
					out |= brush << 1;
				else
					out |= brush >> 1;
			} else {
				out |= brush;
			}
			break;
		default:
			out |= brush;
			break;
		}
	}

	if (keys & KEY_R)
		out <<= 12;

	keyb = out;

	play(keyb);
}

void
play(uint32_t buf)
{
	static int f[4] = {0};

	for (int i = 0; i < 26; i++) {
		if ((buf >> i) & 1)
			continue;

		for (int j = 0; j < 4; j++) {
			if (f[j] == notes[i])
				f[j] = 0;
		}
	}

	for (int i = 0; i < 26; i++) {
		bool present = false;

		if (!((buf >> i) & 1))
			continue;

		for (int j = 0; j < 4; j++) {
			if (f[j] == notes[i]) {
				present = true;
				break;
			}
		}
		if (present)
			continue;

		for (int j = 0; j < 4; j++) {
			if (!f[j]) {
				f[j] = notes[i];
				break;
			}
		}
	}

	for (int j = 0; j < 4; j++) {
		if (!f[j]) {
			soundSetVolume(beep[j], 0);
		} else {
			soundSetFreq(beep[j], f[j] * 8);
			soundSetVolume(beep[j], 96);
		}
	}

	draw_scale();
}

void
handle_ui(void)
{
	if (false && !(keys & (KEY_SELECT | KEY_START)))
		return;

	static char cursor = 0;

	// 8x8 font -> 2^3
	int y = SCREEN_HEIGHT >> 5; // 3 (divide by 8) + 2 (divide by 4)
	int x = (SCREEN_WIDTH >> 6) - 1;

	iprintf("\x1b[%d;%df ", y + cursor, x);

	if (pull(KEY_SELECT))
		cursor = (cursor + 1) % scales_len;
	else if (pull(KEY_START))
		cursor = (cursor + scales_len - 1) % scales_len; // unsigned

	scale = scales[cursor];

	iprintf("\x1b[%d;%df>", y + cursor, x);

	draw_scale();
}

void
draw_menu(void)
{
	// 8x8 font -> 2^3
	int x = (SCREEN_WIDTH >> 5) - 1; // 3 (divide by 8) + 2 (divide by 4)
	int y = SCREEN_HEIGHT >> 5;

	for (int i = 0; i < scales_len; i++)
		iprintf("\x1b[%d;%df%s", y + i, x, scale_names[i]);

	iprintf("\x1b[%d;%df>", y, x >> 1);
}

#define draw_lk(x, y, c) \
	do { \
		for (int col = x + 1; col < x + nkw - akw / 2; col++) { \
			for (int row = y; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
		for (int col = x + nkw - akw / 2; col < x + nkw; col++) { \
			for (int row = y + (h * 2) / 3; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
	} while (0)

#define draw_rk(x, y, c) \
	do { \
		for (int col = x + 1; col < x + akw / 2; col++) { \
			for (int row = y + (h * 2) / 3; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
		for (int col = x + akw / 2; col < x + nkw; col++) { \
			for (int row = y; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
	} while (0)

#define draw_mk(x, y, c) \
	do { \
		for (int col = x + 1; col < x + akw / 2; col++) { \
			for (int row = y + (h * 2) / 3; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
		for (int col = x + akw / 2; col < x + nkw - akw / 2; col++) { \
			for (int row = y; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
		for (int col = x + nkw - akw / 2; col < x + nkw; col++) { \
			for (int row = y + (h * 2) / 3; row < y + h; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
	} while (0)

#define draw_ak(x, y, c) \
	do { \
		for (int col = x; col < x + akw; col++) { \
			for (int row = y; row < y + (h * 2) / 3; row++) { \
				vga[col + row * SCREEN_WIDTH] = c; \
			} \
		} \
	} while (0)

void
draw_scale(void)
{
	int x = SCREEN_WIDTH >> 3;
	int y = SCREEN_HEIGHT / 3;
	int off = 0;

	int nkw = (SCREEN_WIDTH - (x << 1)) / 15;
	int akw = (nkw * 3) / 5;
	int h = SCREEN_HEIGHT - (y << 1);

	int white, black;

	for (int oct = 0; oct < 2; oct++) {
		for (int i = 0; i < 14; i++) {
			if (i >= 12 && !oct)
				break;

			switch (scale[i % 12]) {
			case NATURAL:
				white = RGB15(25, 31, 31);
				break;
			case SHARP:
			case FLAT:
				white = RGB15(25, 25, 25);
				break;
			case SKIP:
				white = RGB15(25, 25, 25);
				if (scale[(i % 12) - 1] == SHARP
						|| scale[i + 1] == FLAT)
					black = RGB15(2, 10, 10);
				else
					black = RGB15(2, 2, 2);
				break;
			}

			if ((keyb >> (i + oct * 12)) & 1) {
				white = RGB15(31, 20, 0);
				black = RGB15(20, 10, 0);
			}

			switch (key_types[i % 12]) {
			case LEFT_KEY:
				draw_lk(x + off, y, white);
				off += nkw;
				break;
			case MIDDLE_KEY:
				draw_mk(x + off, y, white);
				off += nkw;
				break;
			case RIGHT_KEY:
				draw_rk(x + off, y, white);
				off += nkw;
				break;
			case ACCIDENTAL_KEY:
				draw_ak(x + off - akw / 2, y, black);
				break;
			}
		}
	}
}
