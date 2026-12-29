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

extern int gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern void GsSortLine(HudLine *, void *, int), GsSortSprite(HudSprite *, void *, int), gsSortBox(void *, void *, int);
extern HudSprite gGaugePanel;
extern HudLine gGaugeLines[];
extern int gGaugePoints[], gGaugePosition[], gGaugeValue;
extern u8 gGaugeBox[];

#define LINE (*(HudLine *)((char *)gGaugeLines + temp))
#define POINT(n) (*(u16 *)((char *)gGaugePoints + temp + (n)))

void drawHudGauge(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    value = (u16)gAimOffsetX;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gGaugePanel.x;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(short *)a = value - 144;
    value = (u16)gAimOffsetY;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(short *)(a + 2) = value - 100;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
    i = 0;
    do {
        temp = i << 4;
        value = POINT(0);
        b = (u16)gAimOffsetX;
        a = (u16)gAimOffsetY;
        LINE.x0 = value + b;
        value = POINT(4);
        LINE.y0 = value + a;
        value = POINT(8);
        LINE.x1 = value + b;
        value = POINT(12);
        b = (int)gAimTable;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        c = 1;
        __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
        LINE.y1 = value + a;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        a = (int)gGaugeLines;
        GsSortLine((HudLine *)(temp + a), (void *)b, c);
    } while (++i < 4);
    value = gGaugeValue;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    temp = 750;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = value / temp;
    b = (int)gGaugeBox + 8;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    *(short *)b = temp;
    if (value < 1800) {
        ((u8 *)b)[4] = 255;
        ((u8 *)b)[5] = 0;
        ((u8 *)b)[6] = 0;
    }
    a = (int)gGaugePosition;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)a;
    temp = (u16)gAimOffsetX;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    b = (int)gGaugeBox + 4;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    *(short *)b = value + temp;
    value = *(u16 *)(a + 4);
    temp = (u16)gAimOffsetY;
    *(short *)(b + 2) = value + temp;
    value = *(u16 *)(b + 4);
    a = b - 4;
    if (value) {
        b = (int)gAimTable;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    } else {
        if (!gGaugeValue) return;
        a = (int)gGaugeBox + 8;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        *(short *)a = 1;
        b = (int)gAimTable;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        a -= 8;
    }
    gsSortBox((void *)a, (void *)b, 1);
}
