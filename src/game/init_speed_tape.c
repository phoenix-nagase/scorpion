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

extern HudSprite gSpeedTapePointer, gSpeedTapeUnit, gSpeedTapeMarks[], gSpeedTapeDigits[];
extern HudLine gSpeedTapeLines[];
extern int gSpeedTapeAxisX, gSpeedTapeEndY, gSpeedTapePoints[], gSpeedTapeLabels[], gSpeedTapeUnitPos[], gSpeedTapePointerX;

#define LINE (*(HudLine *)((int)gSpeedTapeLines + value))
#define POINT (*(int *)((int)gSpeedTapePoints + value))
#define END (*(int *)((int)gSpeedTapePoints + value + 8))
#define DIGIT (*(HudSprite *)((int)gSpeedTapeDigits + offset))
#define MARK (*(HudSprite *)((int)gSpeedTapeMarks + offset))

void initSpeedTape(void) {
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
    b = -106;
    a = -102;
    do {
        value = i << 4;
        LINE.attribute = attr;
        LINE.r = temp;
        LINE.g = temp;
        LINE.b = temp;
        POINT = b;
        END = a;
    } while (++i < 7);
    ptr = &gSpeedTapePoints[24];
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    a = -104;
    ptr[0] = a;
    ptr[1] = -60;
    ptr[2] = a;
    ptr[3] = 40;
    i = 0;
    base = (int)gSpeedTapeMarks;
    j = 44;
    row = 8;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    do {
        offset = i * 36;
        initHudSprite((HudSprite *)(offset + base));
        MARK.u = j;
        MARK.v = row;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        value = gSpeedTapeAxisX;
        temp = i << 3;
        i++;
        *(int *)((int)gSpeedTapeLabels + temp) = value - 12;
    } while (i < 6);
    j = 0;
    base = (int)gSpeedTapeDigits;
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
    initHudSprite(&gSpeedTapePointer);
    temp = (int)&gSpeedTapePointer.u;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    ((u8 *)temp)[0] = 120;
#if defined(REGION_EUR) || defined(REGION_JPN)
    offset = 16;
    ((u8 *)temp)[1] = offset;
#else
    ((u8 *)temp)[1] = 16;
#endif
    value = gSpeedTapeAxisX;
    ptr = &gSpeedTapePointerX;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    ptr[0] = value + 4;
    value = gSpeedTapeEndY;
    a = (int)&gSpeedTapeUnit;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ptr[1] = value - 3;
    initHudSprite((HudSprite *)a);
    temp = (int)&gSpeedTapeUnit.w;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
#if defined(REGION_EUR) || defined(REGION_JPN)
    ((short *)temp)[0] = 40;
    ((u8 *)temp)[6] = 0;
    ((u8 *)temp)[7] = offset;
#else
    ((short *)temp)[0] = 16;
    ((u8 *)temp)[6] = 40;
    ((u8 *)temp)[7] = 80;
#endif
    a = (int)&gSpeedTapePoints[24];
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = ((int *)a)[0];
    b = (int)gSpeedTapeUnitPos;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
#if defined(REGION_EUR) || defined(REGION_JPN)
    ((int *)b)[0] = value - 20;
#else
    ((int *)b)[0] = value - 8;
#endif
    value = ((u16 *)temp)[1];
    temp = ((int *)a)[3];
    ((int *)b)[1] = ((unsigned)value >> 1) + temp;
}
