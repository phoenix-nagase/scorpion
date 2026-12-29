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
extern int gHudMarkerCount;
extern HudSprite gHudMarkers[16];

void initHudMarkers(void) {
    int i;
    gHudMarkerCount = 0;
    for (i = 0; i < 16; i++) {
        initHudSprite(&gHudMarkers[i]);
        gHudMarkers[i].attribute = 0x40000000;
        gHudMarkers[i].w = 64;
        gHudMarkers[i].h = 16;
        gHudMarkers[i].u = 0;
        gHudMarkers[i].v = 144;
        gHudMarkers[i].cx = 48;
    }
}
