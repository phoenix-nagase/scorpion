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

extern int gAmmoPos[], gAmmoStatus, gAmmoPrevious, gMissilePos[], gGunPos[];
extern HudSprite gAmmoIcons[], gAmmoFrames[], gMissileLabel, gMissileDigits[], gGunLabel, gGunDigits[];
typedef struct { int attribute; s16 x, y, w, h; u8 r, g, b, pad; } CueBox;
extern CueBox gMissileBox, gGunBox;

#define ICON(a) (*(HudSprite *)((int)(a) + offset))

void initAmmoDisplay(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int v __asm__("$18");
    register int u __asm__("$19");
    register int base __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register CueBox *box __asm__("$3");

    value = (int)gAmmoPos;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    ((int *)value)[0] = -128;
    ((int *)value)[1] = 80;
    i = 0;
    v = (int)gAmmoIcons;
    __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + v));
        a = (int)gAmmoFrames;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        initHudSprite((HudSprite *)(offset + a));
        value = 16;
        ICON(gAmmoFrames).h = value;
        value = 88;
        ICON(gAmmoIcons).u = value;
        value = 8;
        ICON(gAmmoIcons).v = value;
        value = 96;
        ICON(gAmmoFrames).u = value;
    } while (++i < 10);
    value = gAmmoStatus;
    a = (int)&gMissileLabel;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    gAmmoPrevious = value;
    i = 0;
    initHudSprite((HudSprite *)a);
    temp = (int)&gMissileLabel.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((short *)temp)[0] = 48;
    ((u8 *)temp)[6] = 64;
    ((u8 *)temp)[7] = 16;
    temp = (int)gMissilePos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((int *)temp)[0] = -80;
    ((int *)temp)[1] = 88;
    box = &gMissileBox;
    __asm__("" : "=r"(box) : "0"(box)); /* FAKE(asm): preserve load and argument order */
    box->attribute = 0x40000000;
    box->w = 64;
    box->h = 8;
    box->r = 0;
    box->g = 63;
    box->b = 0;
    base = (int)gMissileDigits;
    u = 4;
    v = 8;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON(gMissileDigits).w = u;
        ICON(gMissileDigits).v = v;
    } while (++i < 4);
    a = (int)&gGunLabel;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    i = 0;
    initHudSprite((HudSprite *)a);
    a = (int)&gGunLabel.w;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((short *)a)[0] = 32;
    ((u8 *)a)[6] = 56;
    ((u8 *)a)[7] = 8;
    temp = (int)gGunPos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((int *)temp)[0] = 16;
    ((int *)temp)[1] = 88;
    box = &gGunBox;
    __asm__("" : "=r"(box) : "0"(box)); /* FAKE(asm): preserve load and argument order */
    box->attribute = 0x40000000;
    value = ((u16 *)a)[-2];
    base = (int)gGunDigits;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    box->x = value;
    value = ((u16 *)a)[-1];
    u = 4;
    v = 8;
    box->r = 0;
    box->b = 0;
    box->y = value;
    box->w = 64;
    box->h = 8;
    box->g = 63;
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON(gGunDigits).w = u;
        ICON(gGunDigits).v = v;
    } while (++i < 4);
}
