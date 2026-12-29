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

extern u16 GetTPage(int, int, int, int);

void initHudSprite(HudSprite *s) {
    int page = GetTPage(0, 0, 320, 0);
    s->attribute = 0;
    s->w = 8;
    s->h = 8;
    s->tpage = page;
    s->u = 0;
    s->v = 0;
    s->x = 160;
    s->y = 120;
    s->cx = 0;
    s->cy = 480;
    s->r = 128;
    s->g = 128;
    s->b = 128;
    s->mx = 4;
    s->my = 4;
    s->scalex = 0x1000;
    s->scaley = 0x1000;
    s->rotate = 0;
}
