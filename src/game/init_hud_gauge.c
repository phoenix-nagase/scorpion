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

extern HudSprite gGaugePanel;
extern HudLine gGaugeLines[];
extern int gGaugeFirstY, gGaugePoints[], gGaugePosition[];
extern u8 gGaugeBox[];

void initHudGauge(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int i __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int *pts __asm__("$2");
    register int *pos __asm__("$3");
    register u8 *box __asm__("$3");

    initHudSprite(&gGaugePanel);
    i = (int)&gGaugePanel.w;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    ((short *)i)[0] = 18;
    ((u8 *)i)[6] = 136;
    ((u8 *)i)[7] = 16;
    ((short *)i)[-2] = -144;
    ((short *)i)[-1] = -100;
    i = 0;
    b = 0x40000000;
    a = 255;
    do {
        value = i << 4;
        (*(HudLine *)((int)gGaugeLines + value)).attribute = b;
        (*(HudLine *)((int)gGaugeLines + value)).r = a;
        (*(HudLine *)((int)gGaugeLines + value)).g = a;
        (*(HudLine *)((int)gGaugeLines + value)).b = a;
    } while (++i < 4);
    pts = gGaugePoints;
    __asm__("" : "=r"(pts) : "0"(pts)); /* FAKE(asm): preserve load and argument order */
    c = -127;
    pts[0] = c;
    b = -101;
    pts[1] = b;
    a = gGaugePoints[0];
    pts[3] = b;
    pts[5] = b;
    a += 49;
    pts[2] = a;
    pts[4] = a;
    pts[6] = a;
    i = gGaugeFirstY;
    pts[8] = a;
    pts[10] = c;
    pts[12] = c;
    pts[14] = c;
    pts[15] = b;
    i += 9;
    pts[7] = i;
    pts[9] = i;
    pts[11] = i;
    pts[13] = i;
    pos = gGaugePosition;
    __asm__("" : "=r"(pos) : "0"(pos)); /* FAKE(asm): preserve load and argument order */
    pos[0] = -126;
    pos[1] = -100;
    box = gGaugeBox + 8;
    __asm__("" : "=r"(box) : "0"(box)); /* FAKE(asm): preserve load and argument order */
    ((short *)box)[0] = 48;
    ((short *)box)[1] = 8;
    box[4] = 0;
    box[5] = 255;
    box[6] = 64;
}
