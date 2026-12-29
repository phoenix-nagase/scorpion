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

extern void GsSortSprite(HudSprite *, void *, int);
extern void *gAimTable;
extern int gHudMarkerCount, gTrailFrame, gAimOffsetX, gAimOffsetY;
extern HudSprite gHudMarkers[];

void drawHudMarker(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int mask __asm__("$3");
    register HudSprite *sprite __asm__("$4");
    register void *table __asm__("$5");
    register int depth __asm__("$6");

    if (--gHudMarkerCount <= 0) gHudMarkers[0].attribute = 0x40000000;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = gHudMarkerCount;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    mask = 0x40000000;
    if (value <= 20 && !(gTrailFrame & 1)) return;
    sprite = gHudMarkers;
    __asm__("" : "=r"(sprite) : "0"(sprite)); /* FAKE(asm): preserve load and argument order */
    value = sprite->attribute;
    value &= mask;
    depth = 1;
    if (value) return;
    sprite->x = gAimOffsetX - 32;
    value = (u16)gAimOffsetY;
    table = gAimTable;
    sprite->y = value - 24;
    GsSortSprite(sprite, table, depth);
}
