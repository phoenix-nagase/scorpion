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

extern HudSprite gCuePanel;
extern short gCueRect[];
extern u8 gCuePixels[];
typedef struct { int attribute; s16 x, y, w, h; u8 r, g, b, pad; } CueBox;
extern CueBox gCueBackdrop;

void initCuePanel(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int i __asm__("$3");
    register int y __asm__("$4");
    register int x __asm__("$5");
    register int height __asm__("$6");
    register int width __asm__("$7");
    register short *rect __asm__("$3");
    register CueBox *box __asm__("$2");

    rect = gCueRect;
    __asm__("" : "=r"(rect) : "0"(rect)); /* FAKE(asm): preserve load and argument order */
    rect[0] = 380;
    rect[1] = 0;
    rect[2] = 4;
    rect[3] = 208;
    i = 0;
    do {
        gCuePixels[i] = 0;
    } while (++i < 1664);
    initHudSprite(&gCuePanel);
    value = (int)&gCuePanel.w;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    width = 16;
    ((short *)value)[0] = width;
    height = 208;
    ((short *)value)[1] = height;
    x = 128;
    ((short *)value)[-2] = x;
    y = -104;
    ((short *)value)[-1] = y;
    ((u8 *)value)[6] = 240;
    ((u8 *)value)[7] = 0;
    ((short *)value)[4] = 0;
    box = &gCueBackdrop;
    __asm__("" : "=r"(box) : "0"(box)); /* FAKE(asm): preserve load and argument order */
    box->attribute = 0x40000000;
    box->w = width;
    box->h = height;
    box->x = x;
    box->y = y;
    box->r = 0;
    box->g = 63;
    box->b = 0;
}
