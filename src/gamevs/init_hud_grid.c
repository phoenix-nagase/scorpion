#include "types.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} HudSprite;

typedef struct { int x, y; } HudPoint;
typedef struct { int attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } HudLine;

extern void initHudSprite(HudSprite *);
extern HudSprite gGridSprites[];
extern HudLine gGridLines[];

#define LINE (*(HudLine *)((int)gGridLines + value))

void initHudGrid(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int base __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    i = 0;
    a = 0x40000000;
    temp = 255;
    do {
        value = i << 4;
        LINE.attribute = a;
        LINE.r = temp;
        LINE.g = temp;
        LINE.b = temp;
    } while (++i < 12);
    i = 0;
    base = (int)gGridSprites;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        a = i * 36;
        initHudSprite((HudSprite *)(a + base));
    } while (++i < 10);
}
