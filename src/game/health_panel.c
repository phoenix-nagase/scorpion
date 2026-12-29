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


extern int gAimAlert, gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern char gPlayerFlights[];
extern void GsSortSprite(HudSprite *, void *, int);
extern HudSprite gHudPanel;
extern int *gFlightObjects[];
extern int gHudPanelPos[], gTrailFrame;
extern void *gGlyphOrderTable;

void drawHealthPanel(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    temp = *(int *)(gPlayerFlights + 0x11C);
    value = 7;
    temp <<= 8;
    __asm__("" : "=r"(value), "=r"(temp) : "0"(value), "1"(temp)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    value = (int)gFlightObjects[0];
    value = *(int *)(value + 0x44);
    value <<= 8;
    b = value / temp;
    if (b > 6) b = 6;
    c = (int)&gHudPanel.cx;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    value = b << 4;
    *(short *)c = value + 80;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)gHudPanelPos;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)a;
    temp = (u16)gAimOffsetX;
    *(short *)(c - 12) = value + temp;
    value = *(u16 *)(a + 4);
    temp = (u16)gAimOffsetY;
    *(short *)(c - 10) = value + temp;
    if (!b && (gTrailFrame & 2)) *(short *)c = 176;
    b = (int)gGlyphOrderTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    GsSortSprite(&gHudPanel, (void *)b, 1);
}
