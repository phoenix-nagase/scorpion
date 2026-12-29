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
extern int gHudPanelPos[], gRadarPosition[], gTintCounter;
extern short gHudPanelX, gHudPanelY;

void drawHealthPanel(int player) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    value = player * 968;
    temp = *(int *)(gPlayerFlights + value + 0x124);
    value = 7;
    temp <<= 8;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    value = (int)gFlightObjects[player];
    value = *(int *)(value + 0x44);
    value <<= 8;
    b = value / temp;
    if (b > 6) b = 6;
    c = (int)&gHudPanel.cx;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    value = b << 4;
    *(short *)c = value + 80;
    if (!player) {
        value = (u16)gRadarPosition[0];
        temp = (u16)gAimOffsetX;
        value += temp;
        *(short *)(c - 12) = value + 174;
    } else {
        value = (u16)gRadarPosition[0];
        temp = (u16)gAimOffsetX;
        value += temp;
        gHudPanelX = value + 80;
    }
    value = (u16)gHudPanelPos[1];
    temp = (u16)gAimOffsetY;
    a = (int)&gHudPanelY;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value += temp;
    *(short *)a = value + 8;
    if (!b && (gTintCounter & 2)) *(short *)(a + 10) = 176;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    GsSortSprite(&gHudPanel, (void *)b, 1);
}
