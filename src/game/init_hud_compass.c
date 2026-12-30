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

extern int gCompassPos[];
extern HudSprite gCompassFace, gCompassMarkers[], gCompassLabel, gCompassDigits[], gCompassNeedle, gCompassCenter;
extern u16 GetTPage(int, int, int, int);
#define ICON(a) (*(HudSprite *)((int)(a) + offset))

void initHudCompass(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register HudSprite *sprite __asm__("$16");
    register int i __asm__("$17");
    register int v __asm__("$18");
    register int u __asm__("$19");
    register int base __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    sprite = &gCompassFace;
    __asm__("" : "=r"(sprite) : "0"(sprite)); /* FAKE(asm): preserve load and argument order */
    sprite->attribute = 0;
    sprite->w = 128;
    sprite->h = 128;
    sprite->tpage = GetTPage(0, 0, 320, 256);
    sprite->u = 0;
    sprite->v = 0;
    temp = (int)gCompassPos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((int *)temp)[0] = -144;
    ((int *)temp)[1] = -16;
    sprite->cx = 240;
    sprite->cy = 480;
    sprite->b = 128;
    sprite->g = 128;
    sprite->r = 128;
    sprite->mx = 64;
    sprite->my = 64;
    sprite->scalex = 4096;
    sprite->scaley = 4096;
    sprite->rotate = 0xB4000;
    i = 0;
    base = (int)gCompassMarkers;
    u = 208;
    v = 16;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON(gCompassMarkers).u = u;
        ICON(gCompassMarkers).v = v;
    } while (++i < 16);
    temp = (int)&gCompassMarkers[0].u;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[0] = 104;
    a = (int)&gCompassLabel;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[1] = 0;
    initHudSprite((HudSprite *)a);
    temp = (int)&gCompassLabel.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = 32;
    ((u8 *)temp)[6] = 40;
    ((u8 *)temp)[7] = 64;
    i = 0;
    base = (int)gCompassDigits;
    u = 4;
    v = 64;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON(gCompassDigits).w = u;
        ICON(gCompassDigits).v = v;
    } while (++i < 4);
    a = (int)&gCompassNeedle;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    offset = 16;
    initHudSprite((HudSprite *)a);
    temp = (int)&gCompassNeedle.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = offset;
    ((short *)temp)[1] = offset;
    value = 128;
    a = (int)&gCompassCenter;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[6] = value;
    initHudSprite((HudSprite *)a);
    temp = (int)&gCompassCenter.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = offset;
    ((short *)temp)[1] = offset;
    ((u8 *)temp)[6] = 112;
    ((short *)temp)[8] = 8;
    ((short *)temp)[9] = 8;
}
