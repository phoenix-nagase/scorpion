#include "types.h"

extern int gVelocityMatrix[], gDropMatrix[], gFlightObjects[], gObstacleHalfExtents[];
extern void buildObjectRotation(s16 *, int *), gsLoadRotation(int *), SetTransMatrix(int *);
extern void RotTrans(s16 *, int *, int *);

#define HALF(addr, off) (*(u16 *)((addr) + (off)))
#define WORD(addr, off) (*(int *)((addr) + (off)))
#define ROTATE() RotTrans((s16 *)a, (int *)b, (int *)c)

int checkFlightObstacles(int *origin, s16 *probe, int count, int *result) {
    /* FAKE(asm): preserve the original register allocation */
    register int j __asm__("$16");
    register int i __asm__("$17");
    register int x __asm__("$18");
    register int y __asm__("$19");
    register int z __asm__("$20");
    register int *out __asm__("$21");
    register int *base __asm__("$22") = origin;
    register int scale __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int t __asm__("$8");
    s16 offset[4];
    int delta[4], points[32], flags[2];
    volatile int pointBase[2], flagBase[2]; /* FAKE(volatile): preserve the two stack spills */
    volatile int pad[4]; /* FAKE(pad): retain the original frame */
    int n;

    value = base[5];
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    offset[0] = value / temp;
    offset[1] = base[6] / temp;
    value = base[7] / temp;
    x = (int)probe;
    n = count;
    out = result;
    b = (int)gVelocityMatrix;
    a = (int)offset;
    __asm__("" : : "r"(a), "r"(b), "r"(n)); /* FAKE(asm): preserve load and argument order */
    offset[2] = value;
    buildObjectRotation((s16 *)a, (int *)b);
    i = 0;
    if (n > 0) {
        j = (int)points;
        do {
            gsLoadRotation(gVelocityMatrix);
            SetTransMatrix(gDropMatrix);
            temp = i << 3;
            temp += x;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = HALF(temp, 0);
            offset[0] = value;
            value = HALF(temp, 2);
            b = i << 4;
            a = (int)offset;
            offset[1] = value;
            value = HALF(temp, 4);
            b = j + b;
            c = (int)flags;
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            offset[2] = value;
            ROTATE();
        } while (++i < n);
    }
    i = 1;
    scale = 360;
    t = (int)points;
    pointBase[0] = t;
    t = (int)flags;
    flagBase[0] = t;
    do {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = (int)gFlightObjects;
        temp = i << 2;
        j = temp + value;
        __asm__("" : "=r"(j) : "0"(j)); /* FAKE(asm): preserve load and argument order */
        temp = WORD(j, 0);
        if (!WORD(temp, 52)) continue;
        a = WORD(temp, 36);
        if (a < 32) continue;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        if (!a) continue;
        b = WORD(temp, 72);
        value = base[0];
        b -= value;
        b >>= 12;
        delta[0] = b;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = WORD(j, 0);
        a = WORD(value, 76);
        value = base[1];
        a -= value;
        a >>= 12;
        delta[1] = a;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = WORD(j, 0);
        if (b < 0) b = -b;
        temp = base[2];
        value = WORD(value, 80);
        if (a < 0) a = -a;
        b += a;
        __asm__("" : "=r"(value) : "0"(value), "r"(b)); /* FAKE(asm): preserve load and argument order */
        value -= temp;
        value >>= 12;
        delta[2] = value;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        if (value < 0) value = -value;
        b += value;
        if (b > 0xafff) continue;
        a = (int)offset;
        value = WORD(j, 0);
        value = WORD(value, 92);
        offset[0] = -value / scale;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = WORD(j, 0);
        value = WORD(value, 96);
        offset[1] = -value / scale;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = WORD(j, 0);
        value = WORD(value, 100);
        value = -value / scale;
        b = (int)gVelocityMatrix;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        offset[2] = value;
        buildObjectRotation((s16 *)a, (int *)b);
        value = WORD(j, 0);
        temp = WORD(value, 36);
        temp -= 32;
        value = (temp << 1) + temp;
        value <<= 2;
        x = WORD((int)gObstacleHalfExtents + value, 0);
        y = WORD((int)gObstacleHalfExtents + value, 4);
        z = WORD((int)gObstacleHalfExtents + value, 8);
        j = 0;
        if (n <= 0) continue;
        do {
            gsLoadRotation(gVelocityMatrix);
            SetTransMatrix(gDropMatrix);
            t = pointBase[0];
            a = j << 4;
            value = *(u16 *)&delta[0];
            a = t + a;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            temp = HALF(a, 0);
            offset[0] = value - temp;
            value = *(u16 *)&delta[1];
            temp = HALF(a, 4);
            b = (int)out;
            offset[1] = value - temp;
            temp = HALF(a, 8);
            value = *(u16 *)&delta[2];
            c = flagBase[0];
            a = (int)offset;
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            offset[2] = value - temp;
            ROTATE();
            value = out[0];
            if (value < 0) value = -value;
            if (value >= x) continue;
            value = out[1];
            if (value < 0) value = -value;
            if (value >= y) continue;
            value = out[2];
            if (value < 0) value = -value;
            if (value >= z) continue;
            a = (int)offset;
            value = (u16)offset[1];
            b = pointBase[0];
            c = flagBase[0];
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            offset[1] = value + 64;
            ROTATE();
            value = points[0];
            if (value < 0) value = -value;
            if (value > x) goto top; /* FAKE(goto): preserve the shared control path */
            value = points[1];
            if (value < 0) value = -value;
            if (value > y) goto top; /* FAKE(goto): preserve the shared control path */
            value = points[2];
            if (value < 0) value = -value;
            if (value > z) {
top:
                offset[1] -= 64;
hit:
                return j;
            }
            a = (int)offset;
            value = (u16)offset[1];
            b = (int)points;
            c = (int)flags;
            __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
            offset[1] = value - 128;
            ROTATE();
            value = points[0];
            if (value < 0) value = -value;
            if (value > x) goto bottom; /* FAKE(goto): preserve the shared control path */
            value = points[1];
            if (value < 0) value = -value;
            if (value > y) goto bottom; /* FAKE(goto): preserve the shared control path */
            value = points[2];
            if (value < 0) value = -value;
            if (value <= z) goto hit; /* FAKE(goto): preserve the shared control path */
bottom:
            offset[1] += 64;
            return j + 16;
        } while (++j < n);
    } while (++i < 64);
    return -1;
}
