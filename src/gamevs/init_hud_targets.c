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
extern HudSprite gHudTarget;
extern int gHudTargetCount[], gHudTargetLines[], gHudTargetLinesP2[];
extern void initTargetLine(int, void *);

void initHudTargets(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int other __asm__("$18");
    register int base __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = (int)gHudTargetCount;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    ((int *)value)[1] = 0;
    ((int *)value)[0] = 0;
    i = 0;
    base = (int)gHudTargetLines;
    other = (int)gHudTargetLinesP2;
    __asm__("" : "=r"(base), "=r"(other) : "0"(base), "1"(other)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i << 4;
        initTargetLine(0, (void *)(offset + base));
        initTargetLine(1, (void *)(offset + other));
    } while (++i < 16);
    initHudSprite(&gHudTarget);
    temp = (int)&gHudTarget.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = 16;
    ((short *)temp)[1] = 16;
    ((u8 *)temp)[6] = 208;
    ((short *)temp)[-2] = -8;
    ((short *)temp)[-1] = -8;
}
