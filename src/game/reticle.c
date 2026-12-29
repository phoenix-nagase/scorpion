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
extern HudLine gReticleLines[2];
extern HudPoint gReticlePoints[4];
extern HudSprite gReticle;
extern HudPoint gReticlePos;
extern HudSprite gHudIndicators[2];
extern int gHudTargetCount;
extern HudLine gHudTargetLines[16];
extern HudSprite gHudTarget;
extern void initTargetLine(HudLine *);

void initHudReticle(void) {
    int i;
    for (i = 0; i < 2; i++) {
        gReticleLines[i].attribute = 0x40000000;
        gReticleLines[i].r = 255;
        gReticleLines[i].g = 255;
        gReticleLines[i].b = 255;
    }
    gReticlePoints[0].x = -88;
    gReticlePoints[0].y = 0;
    gReticlePoints[1].x = -12;
    gReticlePoints[1].y = 0;
    gReticlePoints[2].x = 12;
    gReticlePoints[2].y = 0;
    gReticlePoints[3].x = 88;
    gReticlePoints[3].y = 0;
    initHudSprite(&gReticle);
    gReticle.w = gReticle.h = 16;
    gReticle.u = 160;
    gReticlePos.x = -8;
    gReticlePos.y = -5;
}

void initHudIndicators(void) {
    int i;
    for (i = 0; i < 2; i++) {
        initHudSprite(&gHudIndicators[i]);
        gHudIndicators[i].w = 15;
        gHudIndicators[i].h = 15;
        gHudIndicators[i].mx = 7;
        gHudIndicators[i].my = 7;
        gHudIndicators[i].u = 144;
    }
}

void initHudTargets(void) {
    int i;
    gHudTargetCount = 0;
    for (i = 0; i < 16; i++) {
        initTargetLine(&gHudTargetLines[i]);
    }
    initHudSprite(&gHudTarget);
    gHudTarget.w = 16;
    gHudTarget.h = 16;
    gHudTarget.u = 208;
    gHudTarget.x = -8;
    gHudTarget.y = -8;
}
