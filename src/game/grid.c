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
extern HudSprite gGridSprites[10];
extern HudLine gGridLines[12];

void initHudGrid(void) {
    int i;
    for (i = 0; i < 12; i++) {
        gGridLines[i].attribute = 0x40000000;
        gGridLines[i].r = 255;
        gGridLines[i].g = 255;
        gGridLines[i].b = 255;
    }
    for (i = 0; i < 10; i++) {
        initHudSprite(&gGridSprites[i]);
    }
}
