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
extern HudPoint gRadarPosition;
extern HudBox gRadarBox;
extern HudSprite gRadarLabel, gRadarCenter, gRadarBlips[];

void initRadar(void) {
    int i;

    gRadarBox.attribute = 0x40000000;
    gRadarPosition.x = -140;
    gRadarPosition.y = 56;
    gRadarBox.w = 56;
    gRadarBox.h = 56;
    gRadarBox.r = 0;
    gRadarBox.g = 63;
    gRadarBox.b = 0;
    initHudSprite(&gRadarLabel);
    gRadarLabel.w = 16;
    gRadarLabel.v = 64;
    initHudSprite(&gRadarCenter);
    gRadarCenter.attribute = 0x40000000;
    gRadarCenter.u = 208;
    gRadarCenter.v = 16;
    for (i = 0; i < 65; i++) {
        initHudSprite(&gRadarBlips[i]);
        gRadarBlips[i].w = 3;
        gRadarBlips[i].h = 3;
        gRadarBlips[i].u = 128;
        {
            register int v __asm__("$2") = 64; /* FAKE(asm): keep the final UV load inside the loop */
            gRadarBlips[i].v = v;
        }
    }
}
