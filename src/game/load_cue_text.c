#include "types.h"

extern u8 *gCueStrings[];
extern u8 gCuePixels[];
extern short gCueRect[];
extern void expandCueGlyph(u8 *, int);
extern void LoadImage(short *, void *);

void loadCueText(int cue) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register u8 *text __asm__("$17");
    register int base __asm__("$18");
    register int value __asm__("$2");
    register int a __asm__("$4");
    register int b __asm__("$5");

    cue <<= 2;
    text = *(u8 **)((int)gCueStrings + cue);
    value = text[0];
    i = 0;
    if (value) {
        base = (int)gCuePixels;
        __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
        do {
            value = (int)text + i;
            b = *(u8 *)value;
            a = i << 6;
            value = *(u8 *)(value + 1);
            a += base;
            b <<= 8;
            expandCueGlyph((u8 *)a, b | value);
            i += 2;
            value = (int)text + i;
            value = *(u8 *)value;
        } while (value);
    }
    i <<= 6;
    while (i < 1664) {
        gCuePixels[i] = 0;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        i++;
    }
    LoadImage(gCueRect, gCuePixels);
}
