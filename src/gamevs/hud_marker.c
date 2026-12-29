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
extern int gHudMarkerPos[], gTintCounter;
extern HudSprite gHudMarker;

void drawHudMarker(int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int player __asm__("$16") = slot;
    register int value __asm__("$2");
    register int index __asm__("$3");

    __asm__("" : "=r"(player) : "0"(player)); /* FAKE(asm): preserve load and argument order */
    value = gHudMarkerPos[player];
    if (value) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        if (value > 20 || (gTintCounter & 1)) {
            /* FAKE(asm): load the order table before the sprite */
            register void *table __asm__("$5") = gAimTable;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            GsSortSprite(&gHudMarker, table, 1);
        }
        value = (int)gHudMarkerPos;
        index = player << 2;
        index += value;
        __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
        (*(int *)index)--;
    }
}
