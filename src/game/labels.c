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
extern HudSprite gHudShortLabel;
extern HudPoint gHudLabelPos;
extern HudSprite gHudLongLabel;
extern HudSprite gHudPanel;
extern HudPoint gHudPanelPos;

void initHudLabels(void) {
    initHudSprite(&gHudShortLabel);
    gHudShortLabel.w = 40;
    gHudShortLabel.v = 72;
    gHudLabelPos.x = -20;
    gHudLabelPos.y = 12;
    initHudSprite(&gHudLongLabel);
    gHudLongLabel.w = 80;
    gHudLongLabel.u = 40;
    gHudLongLabel.v = 88;
    gHudLongLabel.x = -40;
    gHudLongLabel.y = -20;
}

void initHudPanel(void) {
    initHudSprite(&gHudPanel);
    gHudPanel.w = 24;
    gHudPanel.h = 40;
    gHudPanel.u = 216;
    gHudPanel.v = 88;
    gHudPanelPos.x = 92;
    gHudPanelPos.y = 60;
}
