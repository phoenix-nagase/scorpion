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

typedef struct {
    u16 count;
    HudSprite sprites[1024];
} VersusTextBuffer;

extern VersusTextBuffer gTextBuffers[];

typedef struct { int words[5]; } TextOrderTable;

extern int gTextBufferIndex, gTextTableIndex;
extern TextOrderTable gTextOrderTables[];
extern void GsSortSprite(HudSprite *, TextOrderTable *, int);

void drawTextBuffer(void) {
    unsigned int i;
    register int slot __asm__("$3") = gTextBufferIndex; /* FAKE(asm): preserve the buffer index register */
    HudSprite *s = gTextBuffers[slot].sprites;
    unsigned int count = gTextBuffers[slot].count;
    for (i = 0; i < count; i++, s++) {
        int idx = gTextTableIndex;
        __asm__("" : : "r"(idx)); /* FAKE(asm): fetch the table index before computing the sprite address */
        GsSortSprite(s, &gTextOrderTables[idx], 0);
        slot = gTextBufferIndex;
        count = gTextBuffers[slot].count;
        __asm__("" : "=r"(i) : "0"(i), "r"(count), "r"(s)); /* FAKE(asm): preserve the increment in the count load delay */
    }
    gTextBuffers[gTextBufferIndex].count = 0;
}
