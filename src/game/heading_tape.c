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

extern int gAimAlert, gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern void GsSortLine(HudLine *, void *, int), GsSortSprite(HudSprite *, void *, int);
extern HudLine gHeadingLines[];
extern HudSprite gHeadingMarks[], gHeadingPointer;
extern int gHeadingLinePos[], gHeadingPoints[], gHeadingLabels[], gHeadingPointerPos[];
extern int *gFlightObjects[];

#define LINE(n) (*(HudLine *)((int)gHeadingLines + (n)))
#define ICON(n) (*(HudSprite *)((int)gHeadingMarks + (n)))

void drawHeadingTape(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int heading __asm__("$17");
    register int x __asm__("$18");
    register int parity __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");

    parity = 0;
    i = 0;
    temp = 255;
    do {
        if (gAimAlert) {
            value = i << 4;
            LINE(value).r = temp;
            LINE(value).g = 0;
            LINE(value).b = 0;
        } else {
            value = i << 4;
            LINE(value).r = temp;
            LINE(value).g = temp;
            LINE(value).b = temp;
        }
    } while (++i < 10);
    temp = (int)gHeadingLinePos;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)temp;
    c = (u16)gAimOffsetX;
    b = (u16)gAimOffsetY;
    a = (int)&gHeadingLines[9].x0;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + c;
    value = *(u16 *)(temp + 4);
    *(s16 *)(a + 2) = value + b;
    value = *(u16 *)(temp + 8);
    *(s16 *)(a + 4) = value + c;
    value = *(u16 *)(temp + 12);
    value += b;
    b = (int)gAimTable;
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 6) = value;
    GsSortLine((HudLine *)(a - 4), (void *)b, c);
    value = (int)gFlightObjects[0];
    a = *(int *)(value + 0x60);
    value = *(int *)(value + 0x5C);
    value -= 0x5A000;
    temp = 0xB4000;
    value = (unsigned)value > (unsigned)temp;
    if (!value) {
        a += temp;
        value = 0x168000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        a %= value;
    }
    value = 0x20000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value |= 0xD000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp = a / value;
    heading = temp - 1;
    value = 3072;
    if (heading < 0) heading = temp + 7;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = a / value;
    temp = 60;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = value % temp;
    if (temp >= 30) parity = 1;
    if (temp == 30 && ++heading >= 8) heading = 0;
    value = 3072;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = a / value;
    temp = 30;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = value % temp;
    x = -temp;
    if (x) {
        i = 1;
        heading++;
        x += 30;
        if (heading >= 8) heading = 0;
    } else {
        i = 0;
    }
    x += gHeadingLinePos[0];
    for (; i < 5; i++, x += 30) {
        temp = i << 4;
        a = (int)gHeadingLines;
        value = (u16)gAimOffsetX;
        b = (u16)gAimOffsetY;
        a = temp + a;
        value += x;
        ((HudLine *)a)->x1 = value;
        LINE(temp).x0 = value;
        value = *(u16 *)((char *)gHeadingPoints + temp);
        LINE(temp).y0 = value + b;
        value = *(u16 *)((char *)gHeadingPoints + temp + 8);
        value += b;
        b = (int)gAimTable;
        LINE(temp).y1 = value;
        GsSortLine((HudLine *)a, (void *)b, 1);
        if ((i & 1) == parity) {
            if (gAimAlert) {
                value = i >> 1;
                temp = value * 36;
                ICON(temp).cx = 32;
            } else {
                temp = i >> 1;
                value = temp * 36;
                ICON(value).cx = 0;
            }
            temp = i >> 1;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            b = temp * 9;
            value = (u16)gAimOffsetX;
            b <<= 2;
            temp <<= 3;
            value -= 6;
            value = x + value;
            ICON(b).x = value;
            value = *(u16 *)((char *)gHeadingLabels + temp);
            temp = (u16)gAimOffsetY;
            a = (int)gHeadingMarks;
            a = b + a;
            ICON(b).y = value + temp;
            ICON(b).u = heading * 12;
            GsSortSprite((HudSprite *)a, gAimTable, 1);
            if (++heading >= 8) heading = 0;
        }
    }
    if (gAimAlert) gHeadingPointer.cx = 32;
    else gHeadingPointer.cx = 0;
    b = (int)gHeadingPointerPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = (u16)gAimOffsetX;
    a = (int)&gHeadingPointer.x;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    value = *(u16 *)(b + 4);
    temp = (u16)gAimOffsetY;
    b = (int)gAimTable;
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value + temp;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
}
