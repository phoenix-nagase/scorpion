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
typedef struct {
    int attribute;
    s16 x, y;
    u16 w, h;
    u8 r, g, b, pad;
} HudBox;

extern void initHudSprite(HudSprite *);
typedef struct { s8 active; HudSprite sprite; } GlyphSlot;
typedef struct {
    int tag;
    u8 r, g, b, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} HudQuad;

extern GlyphSlot gGlyphQueue[];
extern int gQueuedGlyphs;
extern HudQuad gGlyphHighlight;
extern HudBox gGlyphBackdrop;
extern void SetPolyF4(u8 *);
extern void SetSemiTrans(u8 *, int);

void initGlyphQueue(void) {
    int i;
    for (i = 0; i < 128; i++) {
        gGlyphQueue[i].active = 0;
        gGlyphQueue[i].sprite.attribute = 0;
        gGlyphQueue[i].sprite.tpage = 5;
        gGlyphQueue[i].sprite.cx = 48;
        gGlyphQueue[i].sprite.cy = 480;
        gGlyphQueue[i].sprite.u = gGlyphQueue[i].sprite.v = 0;
        gGlyphQueue[i].sprite.r = gGlyphQueue[i].sprite.g = gGlyphQueue[i].sprite.b = 128;
        gGlyphQueue[i].sprite.w = gGlyphQueue[i].sprite.h = 12;
    }
    gQueuedGlyphs = 0;
    SetPolyF4((u8 *)&gGlyphHighlight);
    SetSemiTrans((u8 *)&gGlyphHighlight, 0);
    gGlyphHighlight.r = 192;
    gGlyphHighlight.g = 160;
    gGlyphHighlight.b = 0;
    gGlyphHighlight.x0 = -130;
    gGlyphHighlight.x1 = 128;
    gGlyphHighlight.x2 = -130;
    gGlyphHighlight.x3 = 128;
    gGlyphBackdrop.attribute = 0x60000000;
    gGlyphBackdrop.x = -160;
    gGlyphBackdrop.y = -120;
    gGlyphBackdrop.w = 320;
    gGlyphBackdrop.h = 240;
    gGlyphBackdrop.r = gGlyphBackdrop.g = gGlyphBackdrop.b = 0;
}

extern void *gGlyphOrderTable;
extern void GsSortSprite(HudSprite *, void *, int);

void drawGlyphQueue(void) {
    int i;
    for (i = 0; i < 128; i++) {
        if (gGlyphQueue[i].active) {
            register void *table __asm__("$5") = gGlyphOrderTable; /* FAKE(asm): load the ordering table before computing the sprite address */
            GsSortSprite(&gGlyphQueue[i].sprite, table, 1);
            gGlyphQueue[i].active = 0;
        }
    }
    gQueuedGlyphs = 0;
}
