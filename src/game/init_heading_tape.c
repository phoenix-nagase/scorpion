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

extern int gHeadingLines[], gHeadingPoints[], gHeadingLabels[], gHeadingPointerPos[];
extern HudSprite gHeadingMarks[], gHeadingPointer;

#define LINE (*(HudLine *)((int)gHeadingLines + value))
#define POINT (*(int *)((int)gHeadingPoints + value))
#define END (*(int *)((int)gHeadingPoints + value + 8))
#define MARK (*(HudSprite *)((int)gHeadingMarks + offset))

void initHeadingTape(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int width __asm__("$18");
    register int base __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int attr __asm__("$6");
    register int *ptr __asm__("$3");

    i = 0;
    attr = 0x40000000;
    temp = 255;
    b = -99;
    a = -93;
    do {
        value = i << 4;
        LINE.attribute = attr;
        LINE.r = temp;
        LINE.g = temp;
        LINE.b = temp;
        POINT = b;
        END = a;
    } while (++i < 10);
    ptr = &gHeadingPoints[35];
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    ptr[0] = -60;
    a = -96;
    ptr[1] = a;
    ptr[2] = 60;
    ptr[3] = a;
    i = 0;
    base = (int)gHeadingMarks;
    width = 12;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        value = i << 4;
        value = POINT;
        temp = i << 3;
        i++;
        *(int *)((int)gHeadingLabels + temp) = value - 8;
        MARK.w = width;
    } while (i < 5);
    initHudSprite(&gHeadingPointer);
    temp = (int)&gHeadingPointer.u;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[0] = 112;
    ((u8 *)temp)[1] = 16;
    ptr = gHeadingPointerPos;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    ptr[0] = -4;
    value = i << 4;
    value = END;
    ptr[1] = value + 2;
}
