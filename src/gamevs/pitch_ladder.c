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

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix *buildViewRotation(ShortVector *, Matrix *);
extern Matrix gDropMatrix;
extern void gsLoadRotation(Matrix *), SetTransMatrix(Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);
extern HudSprite gGridSprites[];
extern HudLine gGridLines[];
extern int gPitchLabels[];
extern char gPlayerFlights[];
#define VIEW(o) (*(int *)(gPlayerFlights + value + (o)))
extern int gAimAlert, gAimOffsetX, gAimOffsetY;
extern void *gAimTable;
extern void GsSortLine(HudLine *, void *, int);
extern void GsSortSprite(HudSprite *, void *, int);

#define LINE(n) (*(HudLine *)((char *)gGridLines + (n)))
#define LABEL(n) (*(HudSprite *)((char *)gGridSprites + (n)))

void drawPitchLadder(int slot) {
    Matrix mat;
    Vector pos;
    ShortVector v;
    volatile int flag; /* FAKE(pad): retain the flag slot before the spills */
    volatile int pad; /* FAKE(pad): keep the first endpoint aligned */
    volatile int leftX, gap, leftY; /* FAKE(pad): keep the two spill slots eight bytes apart */
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int angle __asm__("$18");
    register int *flags __asm__("$19");
    register Vector *result __asm__("$20");
    register ShortVector *input __asm__("$21");
    register int rightX __asm__("$22");
    register int rightY __asm__("$23");
    int end;
    /* FAKE(asm): pin temporary registers across the projection calls */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int x __asm__("$4");
    register int y __asm__("$5");
    register int row __asm__("$6");
    register int player __asm__("$7");
    register int lines __asm__("$8");
    register int outerR __asm__("$9");
    register int innerR __asm__("$10");
    register int innerL __asm__("$11");
    register int outerL __asm__("$12");
    register int spill __asm__("$13");
    register ShortVector *arg __asm__("$4");
    register Vector *dest __asm__("$5");
    register int *f __asm__("$6");
    register Matrix *matrix __asm__("$5");

    player = slot;
    __asm__("" : "=r"(player) : "0"(player)); /* FAKE(asm): preserve load and argument order */
    value = player * 968;
    angle = VIEW(0x5C);
    offset = 0;
    end = 8;
    if (angle < 0) angle += 4095;
    angle >>= 12;
    value = 5;
    __asm__("" : "=r"(value) : "0"(value) : "memory"); /* FAKE(asm): reload object fields */
    angle /= value;
    value = player * 968;
    value = VIEW(0x5C);
    temp = 0x2AAAA;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value <<= 8;
    value /= temp;
    temp = 30;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    row = value % temp;
    if (row >= 15) {
        end = 6;
    } else {
        offset = 2;
        angle--;
        row += 30;
        if (angle < 0) angle = 71;
    }
    i = offset;
    row -= 60;
    if (i < end) {
        outerL = -40;
        innerL = -6;
        innerR = 6;
        outerR = 40;
        lines = (int)gGridLines;
        __asm__("" : "=r"(lines) : "0"(lines)); /* FAKE(asm): preserve load and argument order */
        do {
            x = i << 4;
            LINE(x).x0 = outerL;
            LINE(x).x1 = innerL;
            value = (i + 1) << 4;
            LINE(value).x0 = innerR;
            LINE(value).x1 = outerR;
            y = x + lines;
            value += lines;
            temp = row;
            ((HudLine *)value)->y1 = temp;
            ((HudLine *)value)->y0 = temp;
            ((HudLine *)y)->y1 = temp;
            LINE(x).y0 = temp;
            i += 2;
            row += 30;
        } while (i < end);
    }
    v.y = 0;
    v.x = 0;
    value = player * 968;
    value = VIEW(0x64);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    arg = &v;
    matrix = &mat;
    __asm__("" : "=r"(arg), "=r"(matrix) : "0"(arg), "1"(matrix)); /* FAKE(asm): preserve load and argument order */
    v.z = -value;
    buildViewRotation(arg, matrix);
    gsLoadRotation(&mat);
    SetTransMatrix(&gDropMatrix);
    __asm__("" : : : "$30"); /* FAKE(asm): recompute the local vector address */
    i = offset;
    if (i >= end) return;
    input = &v;
    result = &pos;
    flags = (int *)&flag;
    __asm__("" : "=r"(input), "=r"(result), "=r"(flags) : "0"(input), "1"(result), "2"(flags)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i << 4;
        value = (u16)LINE(offset).x0;
        arg = input;
        v.x = value;
        value = (u16)LINE(offset).y0;
        dest = result;
        f = flags;
        __asm__("" : "=r"(arg), "=r"(dest), "=r"(f) : "0"(arg), "1"(dest), "2"(f)); /* FAKE(asm): preserve load and argument order */
        v.z = 0;
        v.y = value;
        RotTrans(arg, dest, f);
        LINE(offset).x0 = pos.x;
        value = (u16)pos.y;
        arg = input;
        LINE(offset).y0 = value;
        value = (u16)v.x;
        dest = result;
        f = flags;
        __asm__("" : "=r"(arg), "=r"(dest), "=r"(f) : "0"(arg), "1"(dest), "2"(f)); /* FAKE(asm): preserve load and argument order */
        v.x = value - 8;
        RotTrans(arg, dest, f);
        spill = pos.x;
        leftX = spill;
        spill = pos.y;
        leftY = spill;
        value = (u16)LINE(offset).x1;
        arg = input;
        v.x = value;
        value = (u16)LINE(offset).y1;
        dest = result;
        f = flags;
        __asm__("" : "=r"(arg), "=r"(dest), "=r"(f) : "0"(arg), "1"(dest), "2"(f)); /* FAKE(asm): preserve load and argument order */
        v.z = 0;
        v.y = value;
        RotTrans(arg, dest, f);
        LINE(offset).x1 = pos.x;
        value = (u16)pos.y;
        arg = input;
        LINE(offset).y1 = value;
        value = (u16)v.x;
        dest = result;
        f = flags;
        __asm__("" : "=r"(arg), "=r"(dest), "=r"(f) : "0"(arg), "1"(dest), "2"(f)); /* FAKE(asm): preserve load and argument order */
        v.x = value + 8;
        RotTrans(arg, dest, f);
        rightX = pos.x;
        rightY = pos.y;
        value = (u16)LINE(offset).x0;
        x = (u16)gAimOffsetX;
        temp = (u16)gAimOffsetY;
        LINE(offset).x0 = value + x;
        value = (u16)LINE(offset).y0;
        LINE(offset).y0 = value + temp;
        value = (u16)LINE(offset).x1;
        LINE(offset).x1 = value + x;
        value = (u16)LINE(offset).y1;
        LINE(offset).y1 = value + temp;
        if (gAimAlert) {
            LINE(offset).r = 255;
            LINE(offset).g = 0;
            LINE(offset).b = 0;
            gGridSprites[i].cx = 32;
        } else {
            temp = i << 4;
            LINE(temp).r = 255;
            LINE(temp).g = 255;
            LINE(temp).b = 255;
            gGridSprites[i].cx = 0;
        }
        value = i << 4;
        x = (int)gGridLines;
        y = (int)gAimTable;
        __asm__("" : "=r"(x), "=r"(y) : "0"(x), "1"(y)); /* FAKE(asm): preserve load and argument order */
        GsSortLine((HudLine *)(value + x), (void *)y, 1);
        temp = gPitchLabels[angle];
        value = i * 9;
        x = value << 2;
        LABEL(x).w = LABEL(x).h = 12;
        if (temp < 18) {
            LABEL(x).v = 24;
        } else {
            x = i * 36;
            LABEL(x).v = 36;
            temp -= 18;
        }
        LABEL(x).u = temp * 12;
        if (i & 1) {
            value = i * 36;
            temp = rightX - 6;
            LABEL(value).x = temp;
            temp = rightY - 6;
            LABEL(value).y = temp;
            if (--angle < 0) angle = 71;
        } else {
            value = i << 3;
            spill = leftX;
            value = (value + i) << 2;
            temp = spill - 6;
            LABEL(value).x = temp;
            spill = leftY;
            temp = spill - 6;
            LABEL(value).y = temp;
        }
        y = i * 36;
        value = (u16)LABEL(y).x;
        temp = (u16)gAimOffsetX;
        LABEL(y).x = value + temp;
        value = (u16)LABEL(y).y;
        temp = (u16)gAimOffsetY;
        x = (int)gGridSprites;
        x = y + x;
        LABEL(y).y = value + temp;
        GsSortSprite((HudSprite *)x, gAimTable, 1);
    } while (++i < end);
}
