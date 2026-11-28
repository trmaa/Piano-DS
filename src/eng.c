#include <nds.h>
#include "eng.h"

int beep[4];

col_t *vga = VRAM_A;
size_t vga_len = SCREEN_WIDTH * SCREEN_HEIGHT;

kbuf_t keys;

int tick = 1;

void
main(void)
{
	videoSetModeSub(MODE_0_2D | DISPLAY_BG0_ACTIVE);
	vramSetBankC(VRAM_C_SUB_BG);
	PrintConsole bs;
	consoleInit(&bs, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true);

	videoSetMode(MODE_FB0);
	vramSetBankA(VRAM_A_LCD);

	for (int i = 0; i < vga_len; i++)
		vga[i] = RGB15(0, 0, 0);

	soundEnable();
	soundSetMixerVolume(127);

	for (int i = 0; i < 4; i++) {
		beep[i] = soundPlayPSG(DutyCycle_50, 262 * 8, 0, 64);
	}

	setup();

	for (;;) {
		swiWaitForVBlank();

		scanKeys();
		keys = keysHeld();

		loop();

		tick++;
	}
}

int rnd(int n)
{
	srand(time(NULL));
	return rand() % n;
}

pull(key)
{
	static kbuf_t oldk = 0;

	if ((keys & key) && !(oldk & key)) {
		oldk |= key;
		return true;
	}

	if (!(keys & key))
		oldk &= ~key;

	return false;
}
