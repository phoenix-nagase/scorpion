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

extern HudSprite gAltitudeTapePointer, gAltitudeTapeUnit, gAltitudeTapeMarks[], gAltitudeTapeDigits[];
extern HudLine gAltitudeTapeLines[];
extern int gAltitudeTapeAxisX, gAltitudeTapeEndY, gAltitudeTapePoints[], gAltitudeTapeLabels[], gAltitudeTapeUnitPos[], gAltitudeTapePointerX;

#define LINE (*(HudLine *)((int)gAltitudeTapeLines + value))
#define POINT (*(int *)((int)gAltitudeTapePoints + value))
#define END (*(int *)((int)gAltitudeTapePoints + value + 8))
#define DIGIT (*(HudSprite *)((int)gAltitudeTapeDigits + offset))
#define MARK (*(HudSprite *)((int)gAltitudeTapeMarks + offset))

void initAltitudeTape(void) {
    volatile int pad[2]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int i __asm__("$17");
    register int row __asm__("$18");
    register int j __asm__("$19");
    register int base __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int attr __asm__("$6");
    register int *ptr __asm__("$3");

    i = 0;
    attr = 0x40000000;
    temp = 255;
    b = 102;
    a = 106;
    do {
        value = i << 4;
        LINE.attribute = attr;
        LINE.r = temp;
        LINE.g = temp;
        LINE.b = temp;
        POINT = b;
        END = a;
    } while (++i < 7);
    ptr = &gAltitudeTapePoints[24];
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    a = 104;
    ptr[0] = a;
    ptr[1] = -60;
    ptr[2] = a;
    ptr[3] = 40;
    i = 0;
    base = (int)gAltitudeTapeMarks;
    j = 44;
    row = 8;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        MARK.u = j;
        MARK.v = row;
    } while (++i < 6);
    j = 0;
    base = (int)gAltitudeTapeDigits;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        i = 0;
        value = j * 9;
        row = value << 4;
        do {
            offset = i * 36;
            a = offset + base;
            initHudSprite((HudSprite *)(row + a));
            offset += row;
            value = 4;
            DIGIT.w = value;
            value = 8;
            DIGIT.v = value;
        } while (++i < 4);
    } while (++j < 6);
    initHudSprite(&gAltitudeTapePointer);
    temp = (int)&gAltitudeTapePointer.u;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[0] = 128;
#if defined(REGION_EUR) || defined(REGION_JPN)
    offset = 16;
    ((u8 *)temp)[1] = offset;
#else
    ((u8 *)temp)[1] = 16;
#endif
    value = gAltitudeTapeAxisX;
    ptr = &gAltitudeTapePointerX;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    ptr[0] = value - 12;
    value = gAltitudeTapeEndY;
    a = (int)&gAltitudeTapeUnit;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ptr[1] = value - 3;
    initHudSprite((HudSprite *)a);
    temp = (int)&gAltitudeTapeUnit.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
#if defined(REGION_EUR) || defined(REGION_JPN)
    ((short *)temp)[0] = 24;
    ((u8 *)temp)[6] = 40;
    ((u8 *)temp)[7] = offset;
#else
    ((short *)temp)[0] = 8;
    ((u8 *)temp)[6] = 56;
    ((u8 *)temp)[7] = 80;
#endif
    a = (int)&gAltitudeTapePoints[24];
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = ((int *)a)[0];
    b = (int)gAltitudeTapeUnitPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
#if defined(REGION_EUR) || defined(REGION_JPN)
    ((int *)b)[0] = value - 12;
#else
    ((int *)b)[0] = value - 4;
#endif
    value = ((u16 *)temp)[1];
    temp = ((int *)a)[3];
    ((int *)b)[1] = ((unsigned)value >> 1) + temp;
}
