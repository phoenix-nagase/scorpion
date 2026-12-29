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

typedef struct { u16 width, u, v, x; } WarningTile;
extern WarningTile gWarningTiles[];
extern HudSprite gHudSprites[];
extern void *gAimTable;
extern int gTintCounter;
extern void GsSortSprite(HudSprite *, void *, int);

#define FIRST (*(WarningTile *)((char *)gWarningTiles + offset))
#define SECOND (*(WarningTile *)((char *)gWarningTiles + offset + 8))
#define TILE (*(HudSprite *)(ptr - 8))
#define NEXT (*(HudSprite *)(ptr + 28))

void drawWarningTiles(int id) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int divisor __asm__("$3");
    register int offset __asm__("$16");
    register char *ptr __asm__("$17");
    register HudSprite *sprite __asm__("$4");
    register int depth __asm__("$6");
    register void *table __asm__("$5");

    if (!id) {
        value = gTintCounter;
        divisor = 20;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        divisor = value % divisor;
        if (divisor < 4) return;
    }
    offset = id * 16;
    value = FIRST.width;
    ptr = (char *)&gHudSprites[0].w;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    TILE.w = value;
    TILE.u = FIRST.u;
    TILE.v = FIRST.v;
    value = FIRST.x;
    table = gAimTable;
    sprite = &TILE;
    depth = 1;
    __asm__("" : "=r"(sprite), "=r"(depth) : "0"(sprite), "1"(depth)); /* FAKE(asm): preserve load and argument order */
    TILE.x = value;
    GsSortSprite(sprite, table, depth);
    value = SECOND.width;
    NEXT.w = value;
    if (value) {
        NEXT.u = SECOND.u;
        NEXT.v = SECOND.v;
        value = SECOND.x;
        table = gAimTable;
        sprite = &NEXT;
        depth = 1;
        __asm__("" : "=r"(sprite), "=r"(depth) : "0"(sprite), "1"(depth)); /* FAKE(asm): preserve load and argument order */
        NEXT.x = value;
        GsSortSprite(sprite, table, depth);
    }
}
