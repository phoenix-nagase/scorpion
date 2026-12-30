#include "types.h"

extern int gViewRotation[], gTerrainView[], gVelocityMatrix[], gDropMatrix[];
extern int gSoundSlots[], gSoundCues[];
extern void buildObjectRotation(int, int), gsTransposeMatrix(int, int), gsLoadRotation(int);
extern void SetTransMatrix(int), playPackedCue(int, int, int, int);
extern int gsLengthRoot(int), projectSoundPosition(int, int);

#define SLOT(offset, field) (*(int *)((int)gSoundSlots + (offset) + (field)))

void playPositionedSounds(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int scale __asm__("$16");
    register int i __asm__("$17");
    register int limit __asm__("$18");
    register int view __asm__("$19");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    volatile int pad[4]; /* FAKE(pad): retain the original frame */
    s16 pos[4], screen[4];
    int matrix[8];

    a = (int)gViewRotation;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)a;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    pos[0] = value / temp;
    pos[1] = *(int *)(a + 4) / temp;
    value = *(int *)(a + 8) / temp;
    scale = (int)matrix;
    b = scale;
    a = (int)pos;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    pos[2] = value;
    buildObjectRotation(a, b);
    b = (int)gVelocityMatrix;
    gsTransposeMatrix(scale, b);
    a = (int)gVelocityMatrix;
    i = 0;
    gsLoadRotation(a);
    SetTransMatrix((int)gDropMatrix);
    limit = 16383;
    view = (int)gTerrainView;
    __asm__("" : "=r"(limit), "=r"(view) : "0"(limit), "1"(view)); /* FAKE(asm): preserve load and argument order */
    do {
        value = (i << 1) + i;
        a = value << 3;
        if (SLOT(a, 0)) {
            b = SLOT(a, 4);
            value = *(int *)view;
            b -= value;
            b >>= 12;
            pos[0] = b;
            b = (s16)b;
            b *= b;
            __asm__("nop" : "=r"(b) : "0"(b)); /* FAKE(asm): retain padding after mflo */
            temp = SLOT(a, 8);
            value = *(int *)(view + 4);
            temp -= value;
            temp >>= 12;
            pos[1] = temp;
            temp = (s16)temp;
            temp *= temp;
            __asm__("nop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            a = SLOT(a, 12);
            value = *(int *)(view + 8);
            a -= value;
            a >>= 12;
            pos[2] = a;
            a = (s16)a;
            a *= a;
            __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
            b += temp;
            scale = gsLengthRoot(b + a);
            if (scale < 16384) {
                projectSoundPosition((int)pos, (int)screen);
                d = screen[0] - 160;
                scale = limit - scale;
                if (d < -511) d = -511;
                else if (d > 511) d = 511;
                value = 512;
                if (d < 0) {
                    d += 512;
                    value = d << 12;
                    d = value / limit;
                    c = 128;
                } else {
                    c = value - d;
                    value = c << 12;
                    d = 128;
                    c = value / limit;
                }
                c *= scale;
                __asm__("nop\n\tnop" : "=r"(c) : "0"(c)); /* FAKE(asm): retain padding after mflo */
                c /= limit;
                d *= scale;
                __asm__("nop\n\tnop" : "=r"(d) : "0"(d)); /* FAKE(asm): retain padding after mflo */
                d /= limit;
                value = ((i << 1) + i) << 3;
                value = SLOT(value, 20);
                value <<= 3;
                a = *(int *)((int)gSoundCues + value);
                b = *(int *)((int)gSoundCues + value + 4);
                playPackedCue(a, b, c, d);
            }
            value = ((i << 1) + i) << 3;
            SLOT(value, 0) = 0;
        }
    } while (++i < 16);
}
