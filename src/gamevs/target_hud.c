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

extern int gTargetHudState[], gTargetHudIndex[], gTargetHudCount, gTargetHudFrame;
extern HudSprite gTargetHudCenter[], gTargetHudIcons[], gTargetHudLabels[], gTargetHudMarkers[], gTargetHudDigits[];
extern HudLine gTargetHudLines[];
extern void initHudSprite(HudSprite *);

#define ICON(a) (*(HudSprite *)((char *)(a) + offset))

void initTargetHud(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int h __asm__("$18");
    register int w __asm__("$19");
    register int size __asm__("$20");
    register int base __asm__("$21");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int white __asm__("$4");
    register int lines __asm__("$5");
    register int attr __asm__("$6");

    value = (int)gTargetHudState;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    ((int *)value)[0] = 0;
    ((int *)value)[1] = 0;
    temp = (int)gTargetHudIndex;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((int *)temp)[0] = -1;
    ((int *)temp)[2] = -1;
    i = 0;
    size = (int)gTargetHudCenter;
    w = 0x40000000;
    h = 16;
    __asm__("" : "=r"(size) : "0"(size)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + size));
        ICON(gTargetHudCenter).attribute = w;
        ICON(gTargetHudCenter).w = h;
        ICON(gTargetHudCenter).h = h;
        value = 224;
        ICON(gTargetHudCenter).u = value;
    } while (++i < 2);
    i = 0;
    attr = 0x40000000;
    lines = (int)gTargetHudLines;
    white = 255;
    __asm__("" : "=r"(lines) : "0"(lines)); /* FAKE(asm): preserve load and argument order */
    do {
        temp = i << 4;
        (*(HudLine *)((char *)gTargetHudLines + temp)).attribute = attr;
        value = temp + lines;
        ((HudLine *)value)->b = white;
        ((HudLine *)value)->g = white;
        (*(HudLine *)((char *)gTargetHudLines + temp)).r = white;
    } while (++i < 4);
    gTargetHudCount = 0;
    gTargetHudFrame = 0;
    i = 0;
    w = 16;
    h = 8;
    do {
        offset = i * 36;
        initHudSprite(&ICON(gTargetHudIcons));
        ICON(gTargetHudIcons).w = w;
        ICON(gTargetHudIcons).h = w;
        ICON(gTargetHudIcons).mx = h;
        ICON(gTargetHudIcons).my = h;
        ICON(gTargetHudIcons).u = 176;
        initHudSprite(&ICON(gTargetHudLabels));
        ICON(gTargetHudLabels).w = w;
        ICON(gTargetHudLabels).h = h;
        initHudSprite(&ICON(gTargetHudMarkers));
        ICON(gTargetHudMarkers).w = w;
        ICON(gTargetHudMarkers).h = h;
        ICON(gTargetHudMarkers).u = 160;
        ICON(gTargetHudMarkers).v = 56;
    } while (++i < 16);
    i = 0;
    base = (int)gTargetHudDigits;
    size = 4;
    w = 6;
    h = 88;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        ICON(gTargetHudDigits).w = size;
        ICON(gTargetHudDigits).h = w;
        ICON(gTargetHudDigits).v = h;
    } while (++i < 4);
}
