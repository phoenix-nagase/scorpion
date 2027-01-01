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
extern HudSprite gAltitudeIcon, gAltitudeUnitIcon, gAltitudeDigits[];
extern int gAltitudePosition[];

#define ICON (*(HudSprite *)((int)gAltitudeDigits + offset))

int initAltitudeDisplay(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int v __asm__("$18");
    register int u __asm__("$19");
    register int base __asm__("$20");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    temp = (int)gAltitudePosition;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((int *)temp)[0] = 24;
    a = -104;
    ((int *)temp)[1] = a;
    ((int *)temp)[2] = 36;
    ((int *)temp)[3] = a;
    a = (int)&gAltitudeIcon;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    i = 0;
    initHudSprite((HudSprite *)a);
    temp = (int)&gAltitudeIcon.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = 16;
    ((u8 *)temp)[6] = 40;
    ((u8 *)temp)[7] = 16;
    base = (int)gAltitudeDigits;
    u = 4;
    v = 8;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON.w = u;
        ICON.v = v;
    } while (++i < 5);
    initHudSprite(&gAltitudeUnitIcon);
    temp = (int)&gAltitudeUnitIcon.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = 8;
    ((u8 *)temp)[6] = 56;
#ifdef REGION_EUR
    ((u8 *)temp)[7] = 16;
#else
    ((u8 *)temp)[7] = 80;
#endif
    return 0;
}
