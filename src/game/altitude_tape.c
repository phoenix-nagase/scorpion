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

extern void GsSortSprite(HudSprite *, void *, int);
extern void GsSortLine(HudLine *, void *, int);
extern int drawHudNumber(HudSprite *, int, int, int); /* PROTO: the fifth argument is written to sp+16 separately */
extern int gAimAlert, gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern HudSprite gAltitudeTapePointer, gAltitudeTapeUnit, gAltitudeTapeMarks[], gAltitudeTapeDigits[];
extern HudLine gAltitudeTapeLines[];
extern int gAltitudeTapePoints[], gAltitudeTapeLabels[], gAltitudeTapeUnitPos[], gAltitudeTapePointerX;
extern int gRangeOriginY, gAltitudeTapeScale, gAltitudeTapeStep, gAltitudeTapeMinimum;
extern short gSpeedTapeBaseY, gAltitudeTapePointerY;

#define LINE(n) (*(HudLine *)((int)gAltitudeTapeLines + (n)))
#define DIGIT (*(HudSprite *)((int)gAltitudeTapeDigits + value))
#define MARK(n) (*(HudSprite *)((int)gAltitudeTapeMarks + (n)))
#define POINT(n) (*(int *)((int)gAltitudeTapePoints + (n)))
#define TEXT(n) (*(int *)((int)gAltitudeTapeLabels + (n)))

void drawAltitudeTape(void) {
    volatile int number[4]; /* FAKE(pad): keep the fifth argument in its outgoing slot */
    int lines;
    /* FAKE(asm): preserve the original register allocation */
    register int size __asm__("$16");
    register int i __asm__("$17");
    register int off __asm__("$18");
    register int num __asm__("$19");
    register int y __asm__("$20");
    register int white __asm__("$21");
    register int count __asm__("$22");
    register int palette __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int e __asm__("$7");

    value = gAimAlert;
    __asm__("" : : "r"(value) : "$16","$17","$18","$19","$20","$21","$22","$23","$30","$31"); /* FAKE(asm): keep the frame saves before setting the line count */
    count = 6;
    if (value) {
        gAltitudeTapePointer.cx = 32;
        gAltitudeTapeUnit.cx = 32;
        value = (int)&gAltitudeTapeLines[6].r;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)value)[0] = 255;
        ((u8 *)value)[1] = 0;
        ((u8 *)value)[2] = 0;
    } else {
        gAltitudeTapePointer.cx = 0;
        gAltitudeTapeUnit.cx = 0;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        temp = (int)&gAltitudeTapeLines[6].r;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)temp)[0] = 255;
        ((u8 *)temp)[1] = 255;
        ((u8 *)temp)[2] = 255;
    }
    size = (int)&gRangeOriginY;
    __asm__("" : "=r"(size) : "0"(size)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)size;
    num = -value;
    value = gAltitudeTapeScale;
    value = num / value;
    num = value + 5;
    value = (unsigned)num >> 31;
    value = num + value;
    num = value >> 1;
    value = 10000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    num %= value;
    c = (u16)gAimOffsetX;
    temp = (int)&gAltitudeTapePoints[24];
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)temp;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    b = (u16)gAimOffsetY;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gAltitudeTapeLines[6].x0;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((s16 *)a)[0] = value + c;
    value = *(u16 *)(temp + 4);
    ((s16 *)a)[1] = value + b;
    value = *(u16 *)(temp + 8);
    ((s16 *)a)[2] = value + c;
    value = *(u16 *)(temp + 12);
    value += b;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    ((s16 *)a)[3] = value;
    GsSortLine((HudLine *)(a - 4), (void *)b, c);
    value = *(int *)size;
    y = -value;
    value = gAltitudeTapeStep;
    value = y / value;
    y = value - 10;
    value = 20;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    y %= value;
    if (y) count = 5;
    a = gAltitudeTapePoints[25];
    value = gAltitudeTapeMinimum;
    temp = gRangeOriginY;
    value = -value;
    y += a;
    if (value < temp) {
        count = 6;
        y = a;
        num = 5;
    }
    __asm__("" : "=r"(count) : "0"(count)); /* FAKE(asm): preserve load and argument order */
    i = 0;
    if (count) {
        white = 255;
        palette = 32;
        lines = (int)gAltitudeTapeLines;
        __asm__("" : "=r"(lines) : "0"(lines)); /* FAKE(asm): preserve load and argument order */
        do {
            if (gAimAlert) {
                value = i << 4;
                LINE(value).r = white;
                LINE(value).g = 0;
                LINE(value).b = 0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                value = i * 36;
                MARK(value).cx = palette;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                temp = 0;
                __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
                value = i * 9;
                a = value << 4;
                do {
                    value = temp * 36;
                    value += a;
                    DIGIT.cx = palette;
                } while (++temp < 4);
            } else {
                value = i << 4;
                LINE(value).r = white;
                LINE(value).g = white;
                LINE(value).b = white;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                value = i * 36;
                MARK(value).cx = 0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                temp = 0;
                __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
                value = i * 9;
                a = value << 4;
                do {
                    value = temp * 36;
                    value += a;
                    DIGIT.cx = 0;
                } while (++temp < 4);
            }
            off = i << 4;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            value = (u16)gAimOffsetY;
            temp = (u16)gAimOffsetX;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            a = off + lines;
            value += y;
            ((HudLine *)a)->y1 = value;
            LINE(off).y0 = value;
            value = (u16)POINT(off);
            LINE(off).x0 = value + temp;
            value = (u16)POINT(off + 8);
            b = (int)gAimTable;
            LINE(off).x1 = value + temp;
            GsSortLine((HudLine *)a, (void *)b, 1);
            if (num) {
                size = i * 9;
                c = *(s16 *)(lines + 100);
                e = LINE(off).y0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                value = size << 4;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a = (int)gAltitudeTapeDigits;
                __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                number[0] = num;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                value = drawHudNumber((HudSprite *)(value + a), 0, c + 4, e - 4);
                temp = i << 3;
                TEXT(temp) = value;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                size <<= 2;
                value = (u16)LINE(off).y0;
                b = (int)gAimTable;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a = (int)gAltitudeTapeMarks;
                __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                MARK(size).y = value - 4;
                __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
                value = (u16)TEXT(temp);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a = size + a;
                MARK(size).x = value;
                GsSortSprite((HudSprite *)a, (void *)b, 1);
            } else {
                a = i * 9;
                value = i << 4;
                e = LINE(value).y0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a <<= 4;
                temp = (int)gAltitudeTapeDigits;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                number[0] = num;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                c = gAltitudeTapeLines[6].x0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                drawHudNumber((HudSprite *)(a + temp), 0, c + 4, e - 4);
            }
            i++;
            y += 20;
            num--;
        } while (i < count);
    }
    value = gAltitudeTapeMinimum;
    temp = gRangeOriginY;
    value = -value;
    if (value < temp) {
        temp = -temp;
        value = gAltitudeTapeStep;
        temp /= value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = (u16)gSpeedTapeBaseY;
        temp += 3;
        value -= temp;
        temp = (u16)gAimOffsetY;
        value += temp;
    } else {
        temp = (u16)gAimOffsetY;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = (u16)gSpeedTapeBaseY;
        temp -= 53;
        value += temp;
    }
    gAltitudeTapePointerY = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gAltitudeTapePointer.x;
    size = (int)&gAimOffsetX;
    __asm__("" : "=r"(a), "=r"(size) : "0"(a), "1"(size)); /* FAKE(asm): preserve load and argument order */
    value = (u16)gAltitudeTapePointerX;
    temp = *(u16 *)size;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
    b = (int)gAltitudeTapeUnitPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = *(u16 *)size;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gAltitudeTapeUnit.x;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    value = *(u16 *)(b + 4);
    temp = (u16)gAimOffsetY;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)(a + 2) = value + temp;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
}
