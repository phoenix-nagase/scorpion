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
extern u16 GetTPage(int, int, int, int);

void initTextBuffers(void) {
    int i, j;
    HudSprite *s;
    for (i = 0; i < 2; i++) {
        gTextBuffers[i].count = 0;
        for (j = 0, s = gTextBuffers[i].sprites; j < 1024; j++, s++) {
            s->tpage = GetTPage(0, 0, 256, 480);
            s->u = 0;
            s->v = 224;
            s->w = 8;
            s->h = 8;
            s->cx = 0;
            s->cy = 511;
            s->mx = 0;
            s->my = 0;
            s->r = s->g = s->b = 128;
            s->attribute = 0x8000000;
        }
    }
    gTextBuffers[0].count = gTextBuffers[1].count = 0;
}
