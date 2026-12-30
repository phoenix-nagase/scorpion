#include "types.h"

extern int gAmmoStatus[], gAmmoPos[], gGlyphOrderTable, gTargetView, gAmmoPrevious;
extern int gTrailFrame, gAmmoRevealCount, gAimAlert, gAimTable;
extern u8 gAmmoFrames[], gAmmoIcons[], gMissileDigits[], gGunDigits[];
extern u8 gMissileLabel[], gMissileBox[], gGunLabel[], gGunBox[];
extern int gMissilePos[], gGunPos[], gAimOffsetX, gAimOffsetY;
extern void GsSortSprite(int, int, int), gsSortBox(int, int, int);
extern void drawHudNumber(int, int, int, int, int);

#define HALF(base, off) (*(u16 *)((int)(base) + (off)))
#define WORD(base, off) (*(int *)((int)(base) + (off)))

void drawAmmoDisplay(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int x __asm__("$17");
    register int y __asm__("$18");
    register int count __asm__("$19");
    register int start __asm__("$20");
    register int limit __asm__("$21");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    volatile int pad[4]; /* FAKE(pad): retain the original frame */

    temp = gAmmoStatus[0];
    value = 10;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    count = temp % value;
    value = (int)gAmmoPos;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    x = WORD(value, 0);
    y = WORD(value, 4);
    temp = gTargetView;
    if (temp == 1) {
        i = 0;
        if (count > 0) {
            start = (int)gAmmoFrames;
            do {
                a = (i << 3) + i;
                a <<= 2;
                HALF(gAmmoFrames, a + 4) = x;
                HALF(gAmmoFrames, a + 6) = y;
                b = gGlyphOrderTable;
                GsSortSprite(a + start, b, 1);
                i++;
                x += 8;
            } while (i < count);
        }
        value = gAmmoStatus[0];
        temp = 10;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        count = value % temp;
        temp = gAmmoPrevious;
        start = x;
        y += 8;
        if (temp != value) {
            if (count == 9) gAmmoRevealCount = 0;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = gAmmoStatus[0];
        }
        gAmmoPrevious = value;
        value = gAmmoRevealCount;
        i = 0;
        if (value > 0) {
            limit = 5;
            __asm__("" : : "r"(limit)); /* FAKE(asm): preserve load and argument order */
again:
            if (i < count) {
                if (i == limit) {
                    x = start;
                    y -= 8;
                }
                a = (i << 3) + i;
                a <<= 2;
                HALF(gAmmoIcons, a + 4) = x;
                HALF(gAmmoIcons, a + 6) = y;
                value = (int)gAmmoIcons;
                b = gGlyphOrderTable;
                GsSortSprite(a + value, b, 1);
                value = gAmmoRevealCount;
                i++;
                x += 8;
                if (i < value) goto again; /* FAKE(goto): preserve the shared control path */
            }
        }
        if (gTrailFrame & 1) {
            if (++gAmmoRevealCount < 10) return;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            gAmmoRevealCount = 9;
        }
        return;
    }
    if (gAimAlert) {
        HALF(gMissileLabel, 16) = 32;
        HALF(gGunLabel, 16) = 32;
        i = 0;
        temp = 32;
        do {
            value = (i << 3) + i;
            value <<= 2;
            HALF(gMissileDigits, value + 16) = temp;
            HALF(gGunDigits, value + 16) = temp;
        } while (++i < 4);
    } else {
        HALF(gMissileLabel, 16) = 0;
        HALF(gGunLabel, 16) = 0;
        i = 0;
        do {
            value = (i << 3) + i;
            value <<= 2;
            HALF(gMissileDigits, value + 16) = 0;
            HALF(gGunDigits, value + 16) = 0;
        } while (++i < 4);
    }
    x = (int)gMissileLabel + 4;
    __asm__("" : "=r"(x) : "0"(x)); /* FAKE(asm): preserve load and argument order */
    temp = (int)gMissilePos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    start = (int)&gAimOffsetX;
    count = (int)&gAimOffsetY;
    c = HALF(temp, 0);
    value = HALF(start, 0);
    i = (int)gMissileBox + 4;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    y = (int)gAmmoStatus;
    __asm__("" : "=r"(y) : "0"(y)); /* FAKE(asm): preserve load and argument order */
    c += value;
    HALF(x, 0) = c;
    d = HALF(temp, 4);
    value = HALF(count, 0);
    a = (int)gMissileDigits;
    b = 1;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    d += value;
    HALF(x, 2) = d;
    HALF(i, 0) = c;
    HALF(i, 2) = d;
    c <<= 16;
    c >>= 16;
    d <<= 16;
    value = WORD(y, 0);
    c += 46;
    d >>= 16;
    drawHudNumber(a, b, c, d, value);
    b = gAimTable;
    GsSortSprite(x - 4, b, 1);
    b = gAimTable;
    gsSortBox(i - 4, b, 1);
    temp = (int)gGunPos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    c = HALF(temp, 0);
    value = HALF(start, 0);
    x = (int)gGunLabel + 4;
    __asm__("" : "=r"(x) : "0"(x)); /* FAKE(asm): preserve load and argument order */
    i = (int)gGunBox + 4;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    c += value;
    HALF(x, 0) = c;
    d = HALF(temp, 4);
    value = HALF(count, 0);
    a = (int)gGunDigits;
    b = 1;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    d += value;
    HALF(x, 2) = d;
    HALF(i, 0) = c;
    HALF(i, 2) = d;
    c <<= 16;
    c >>= 16;
    d <<= 16;
    value = WORD(y, 4);
    c += 46;
    d >>= 16;
    drawHudNumber(a, b, c, d, value);
    b = gAimTable;
    GsSortSprite(x - 4, b, 1);
    b = gAimTable;
    gsSortBox(i - 4, b, 1);
}
