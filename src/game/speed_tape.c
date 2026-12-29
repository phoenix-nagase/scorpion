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
extern HudSprite gSpeedTapePointer, gSpeedTapeUnit, gSpeedTapeMarks[], gSpeedTapeDigits[];
extern HudLine gSpeedTapeLines[];
extern int gSpeedTapePoints[], gSpeedTapeLabels[], gSpeedTapeUnitPos[], gSpeedTapePointerX;
extern int gSpeedTapeRate, gSpeedTapeScale, gSpeedTapeStep, gSpeedTapeMinimum;
extern short gSpeedTapeBaseY;

#define LINE(n) (*(HudLine *)((int)gSpeedTapeLines + (n)))
#define DIGIT (*(HudSprite *)((int)gSpeedTapeDigits + value))
#define MARK(n) (*(HudSprite *)((int)gSpeedTapeMarks + (n)))
#define POINT(n) (*(int *)((int)gSpeedTapePoints + (n)))
#define TEXT(n) (*(int *)((int)gSpeedTapeLabels + (n)))

void drawSpeedTape(void) {
    volatile int number[2]; /* FAKE(pad): keep the fifth argument in its outgoing slot */
    int lines;
    /* FAKE(asm): preserve the original register allocation */
    register int size __asm__("$16");
    register int off __asm__("$17");
    register int i __asm__("$18");
    register int num __asm__("$19");
    register int y __asm__("$20");
    register int white __asm__("$21");
    register int palette __asm__("$22");
    register int horiz __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int e __asm__("$7");

    if (gAimAlert) {
        gSpeedTapePointer.cx = 32;
        gSpeedTapeUnit.cx = 32;
        value = (int)&gSpeedTapeLines[6].r;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)value)[0] = 255;
        ((u8 *)value)[1] = 0;
        ((u8 *)value)[2] = 0;
    } else {
        gSpeedTapePointer.cx = 0;
        gSpeedTapeUnit.cx = 0;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        temp = (int)&gSpeedTapeLines[6].r;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        ((u8 *)temp)[0] = 255;
        ((u8 *)temp)[1] = 255;
        ((u8 *)temp)[2] = 255;
    }
    off = (int)&gSpeedTapeRate;
    __asm__("" : "=r"(off) : "0"(off)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)off;
    temp = gSpeedTapeScale;
    value /= temp;
    num = value + 5;
    value = (unsigned)num >> 31;
    value = num + value;
    num = value >> 1;
    value = 1000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp = num % value;
    size = (int)&gSpeedTapePoints[24];
    __asm__("" : "=r"(size) : "0"(size)); /* FAKE(asm): preserve load and argument order */
    b = (u16)gAimOffsetX;
    value = *(u16 *)size;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gSpeedTapeLines[6].x0;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ((s16 *)a)[0] = value + b;
    value = *(u16 *)(size + 4);
    num = temp;
    if (temp < 0) num = -num;
    temp = (u16)gAimOffsetY;
    ((s16 *)a)[1] = value + temp;
    value = *(u16 *)(size + 8);
    ((s16 *)a)[2] = value + b;
    value = *(u16 *)(size + 12);
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    ((s16 *)a)[3] = value + temp;
    GsSortLine((HudLine *)(a - 4), (void *)b, c);
    temp = *(int *)off;
    value = gSpeedTapeStep;
    value = temp / value;
    y = value - 10;
    value = 20;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    y %= value;
    value = gSpeedTapeMinimum;
    a = *(int *)(size + 4);
    temp = temp < value;
    i = y != 0;
    y += a;
    if (temp) {
        i = 0;
        y = a;
        num = 5;
    }
    if (i < 6) {
        white = 255;
        palette = 32;
        lines = (int)gSpeedTapeLines;
        horiz = (int)&gAimOffsetX;
        __asm__("" : "=r"(lines), "=r"(horiz) : "0"(lines), "1"(horiz)); /* FAKE(asm): preserve load and argument order */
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
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            value = (u16)gAimOffsetY;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            off = i << 4;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            a = off + lines;
            value += y;
            ((HudLine *)a)->y1 = value;
            LINE(off).y0 = value;
            value = (u16)POINT(off);
            temp = *(u16 *)horiz;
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
                a = (int)gSpeedTapeDigits;
                __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                number[0] = num;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                drawHudNumber((HudSprite *)(value + a), 1, c - 28, e - 4);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                size <<= 2;
                value = (u16)LINE(off).y0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a = (int)gSpeedTapeMarks;
                a = size + a;
                MARK(size).y = value - 4;
                value = (u16)TEXT(i << 3);
                temp = *(u16 *)horiz;
                b = (int)gAimTable;
                MARK(size).x = value + temp;
                GsSortSprite((HudSprite *)a, (void *)b, 1);
            } else {
                a = i * 9;
                value = i << 4;
                e = LINE(value).y0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                a <<= 4;
                temp = (int)gSpeedTapeDigits;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                number[0] = num;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                c = gSpeedTapeLines[6].x0;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                drawHudNumber((HudSprite *)(a + temp), 1, c - 20, e - 4);
            }
            i++;
            y += 20;
            num--;
        } while (i < 6);
    }
    temp = gSpeedTapeRate;
    value = gSpeedTapeMinimum;
    if (temp < value) {
        value = gSpeedTapeStep;
        value = temp / value;
        temp = (u16)gSpeedTapeBaseY;
        value += 3;
        temp -= value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = (u16)gAimOffsetY;
        temp += value;
        gSpeedTapePointer.y = temp;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    } else {
        temp = (u16)gAimOffsetY;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = (u16)gSpeedTapeBaseY;
        temp -= 53;
        value += temp;
        gSpeedTapePointer.y = value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
    }
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gSpeedTapePointer.x;
    size = (int)&gAimOffsetX;
    __asm__("" : "=r"(a), "=r"(size) : "0"(a), "1"(size)); /* FAKE(asm): preserve load and argument order */
    value = (u16)gSpeedTapePointerX;
    temp = *(u16 *)size;
    b = (int)gAimTable;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    c = 1;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    *(s16 *)a = value + temp;
    GsSortSprite((HudSprite *)(a - 4), (void *)b, c);
    b = (int)gSpeedTapeUnitPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = *(u16 *)b;
    temp = *(u16 *)size;
    __asm__(""); /* FAKE(asm): preserve load and argument order */
    a = (int)&gSpeedTapeUnit.x;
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
