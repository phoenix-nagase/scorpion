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

extern HudSprite gHudSprites[2];

void initHudSprites(void) {
    int i;

    for (i = 0; i < 2; i++) {
        gHudSprites[i].y = 10;
        gHudSprites[i].attribute = 0;
        gHudSprites[i].tpage = 5;
        gHudSprites[i].r = gHudSprites[i].g = gHudSprites[i].b = 128;
        gHudSprites[i].cx = 48;
        gHudSprites[i].cy = 480;
        gHudSprites[i].h = 16;
    }
}
