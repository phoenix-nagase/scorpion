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
extern HudSprite gSpeedIcon, gSpeedUnitIcon, gSpeedDigits[];
extern int gSpeedPosition[];
extern int gVsFlightRatio;
extern int drawHudNumber(HudSprite *, int, int, int, int);

void drawSpeedDisplay(int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int pos __asm__("$16");
    register int player __asm__("$17") = slot;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int e __asm__("$7");

    if (gAimAlert) gSpeedIcon.cx = 32;
    else gSpeedIcon.cx = 0;
    a = player << 3;
    value = *(u16 *)((char *)gSpeedPosition + a);
    temp = (u16)gAimOffsetX;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    pos = (int)&gSpeedIcon.x;
    c = 1;
    __asm__("" : "=r"(pos), "=r"(c) : "0"(pos), "1"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)pos = value + temp;
    value = *(u16 *)((char *)gSpeedPosition + a + 4);
    temp = (u16)gAimOffsetY;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = pos - 4;
    *(s16 *)(pos + 2) = value + temp;
    GsSortSprite((HudSprite *)a, (void *)b, c);
    value = player * 968;
    value = *(int *)(gPlayerFlights + value + 0x140);
    __asm__(""); /* FAKE(asm): preserve load and argument order */
#ifdef REGION_EUR
    temp = gVsFlightRatio;
#else
    temp = 0x2625B;
#endif
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    a = (int)gSpeedDigits;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    c = *(s16 *)pos;
    e = *(s16 *)(pos + 2);
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    b = 1;
    drawHudNumber((HudSprite *)a, b, c + 24, e, value);
    value = *(u16 *)pos;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gSpeedUnitIcon.x;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + 41;
    value = *(u16 *)(pos + 2);
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
}
