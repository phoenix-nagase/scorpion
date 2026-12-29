#include "types.h"

typedef struct { int attribute; s16 x0, y0, x1, y1; u8 r, g, b, pad; } HudLine;
extern int gReticlePoints[], gAimOffsetX, gAimOffsetY, gAimAlert;
extern HudLine gReticleLines[];
extern void *gAimTable;
extern void GsSortLine(HudLine *, void *, int);

void drawReticleLines(void) {
    /* FAKE(asm): preserve the original register allocation */
    register short *line __asm__("$16");
    register int *coords __asm__("$17");
    register int *dy __asm__("$18");
    register int *dx __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int x __asm__("$4");
    register void *table __asm__("$5");
    register int depth __asm__("$6");
    register HudLine *arg __asm__("$4");

    if (gAimAlert) {
        value = (int)&gReticleLines[0].r;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)value)[0] = ((u8 *)value)[16] = 255;
        ((u8 *)value)[1] = ((u8 *)value)[17] = 0;
        ((u8 *)value)[2] = ((u8 *)value)[18] = 0;
    } else {
        temp = (int)&gReticleLines[0].r;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)temp)[0] = ((u8 *)temp)[16] = 255;
        ((u8 *)temp)[1] = ((u8 *)temp)[17] = 255;
        ((u8 *)temp)[2] = ((u8 *)temp)[18] = 255;
    }
    coords = gReticlePoints;
    dx = &gAimOffsetX;
    __asm__("" : "=r"(coords), "=r"(dx) : "0"(coords), "1"(dx)); /* FAKE(asm): preserve load and argument order */
    value = (u16)coords[0];
    x = (u16)*dx;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    line = &gReticleLines[0].x0;
    dy = &gAimOffsetY;
    __asm__("" : "=r"(line), "=r"(dy) : "0"(line), "1"(dy)); /* FAKE(asm): preserve load and argument order */
    line[0] = value + x;
    value = (u16)coords[1];
    temp = (u16)*dy;
    line[1] = value + temp;
    value = (u16)coords[2];
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    depth = 1;
    line[2] = value + x;
    value = (u16)coords[3];
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    table = gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    arg = (HudLine *)(line - 2);
    __asm__("" : "=r"(arg), "=r"(depth) : "0"(arg), "1"(depth)); /* FAKE(asm): preserve load and argument order */
    line[3] = value + temp;
    GsSortLine(arg, table, depth);
    value = (u16)coords[4];
    x = (u16)*dx;
    line[8] = value + x;
    value = (u16)coords[5];
    temp = (u16)*dy;
    line[9] = value + temp;
    value = (u16)coords[6];
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    depth = 1;
    line[10] = value + x;
    value = (u16)coords[7];
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    table = gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    arg = (HudLine *)(line + 6);
    __asm__("" : "=r"(arg), "=r"(depth) : "0"(arg), "1"(depth)); /* FAKE(asm): preserve load and argument order */
    line[11] = value + temp;
    GsSortLine(arg, table, depth);
}
