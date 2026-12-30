#include "types.h"

extern int gViewRotation[], gTerrainView[], gVelocityMatrix[], gDropMatrix[], gRangeOrigin[];
extern int gTextTableIndex, gViewMode, gWingmanEnabled, gFlightObjects[], gWingmanObject;
extern int gInputDepths[];
extern u16 gInputScreenX[], gInputScreenY[];
extern void buildObjectRotation(int, int), gsTransposeMatrix(int, int), gsLoadRotation(int);
extern void SetTransMatrix(int);
extern int gsLengthRoot(int), projectSoundPosition(int, int);

#define DEPTH(j) (*(int *)((int)gInputDepths + (j)))
#define VISIBLE(j) (*(int *)((int)gInputDepths + (j) + 8))

void projectFlightObjects(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int z __asm__("$16");
    register int y __asm__("$17");
    register int x __asm__("$18");
    register int i __asm__("$19");
    register int entry __asm__("$20");
    register int slot __asm__("$21");
    register int list __asm__("$22");
    register int one __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    s16 vector[4];
    int matrix[8], offset;

    value = gTextTableIndex;
    temp = -240;
    a = (int)gViewRotation;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = value != 0;
    value = -value;
    offset = value & temp;
    value = *(int *)a;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    vector[0] = value / temp;
    vector[1] = *(int *)(a + 4) / temp;
    value = *(int *)(a + 8) / temp;
    z = (int)matrix;
    b = z;
    a = (int)vector;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vector[2] = value;
    buildObjectRotation(a, b);
    b = (int)gVelocityMatrix;
    gsTransposeMatrix(z, b);
    a = (int)gVelocityMatrix;
    i = 1;
    gsLoadRotation(a);
    a = (int)gDropMatrix;
    one = 1;
    SetTransMatrix(a);
    list = (int)gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        slot = value + list;
        __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
        b = *(int *)slot;
        if (!*(int *)(b + 48)) goto hide; /* FAKE(goto): preserve the shared control path */
        if (!*(int *)(b + 52)) {
            if (gWingmanEnabled) {
                entry = *(int *)b;
                if (entry != one || *(int *)(b + 36) >= 32) goto distance; /* FAKE(goto): preserve the shared control path */
                a = gWingmanObject;
                temp = *(int *)(b + 72);
                value = *(int *)(a + 72);
                value -= temp;
                x = value >> 13;
                temp = *(int *)(a + 76);
                value = *(int *)(b + 76);
                y = temp - value;
                temp = *(int *)(a + 80);
                value = *(int *)(b + 80);
                y >>= 13;
                z = temp - value;
                z >>= 13;
                temp = __builtin_abs(x);
                value = __builtin_abs(y);
                temp += value;
                value = __builtin_abs(z);
                temp += value;
                value = 0xAFFF;
                if (temp > value) goto distance; /* FAKE(goto): preserve the shared control path */
                temp = x * x;
                __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
                value = y * y;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                a = z * z;
                __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
                temp += value;
                value = gsLengthRoot(temp + a);
                value <<= 1;
                temp = 0xB4FF;
                temp = value > temp;
                if (temp) goto distance; /* FAKE(goto): preserve the shared control path */
                value = *(int *)slot;
                *(int *)(value + 52) = entry;
            }
            __asm__(""); /* FAKE(asm): preserve load and argument order */
        }
distance:
        value = i << 2;
        entry = value + list;
        a = *(int *)entry;
        b = (int)gRangeOrigin;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)b;
        temp = *(int *)(a + 72);
        x = temp - value;
        temp = *(int *)(a + 76);
        value = *(int *)(b + 4);
        y = temp - value;
        temp = *(int *)(a + 80);
        value = *(int *)(b + 8);
        x >>= 13;
        y >>= 13;
        z = temp - value;
        z >>= 13;
        temp = __builtin_abs(x);
        value = __builtin_abs(y);
        temp += value;
        value = __builtin_abs(z);
        temp += value;
        value = 0xAFFF;
        if (temp <= value) {
            temp = x * x;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            value = y * y;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            a = z * z;
            __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
            temp += value;
            value = gsLengthRoot(temp + a);
            temp = *(int *)entry;
            value <<= 1;
        } else {
            value = i << 2;
            value += list;
            temp = *(int *)value;
            value = 0x100000;
        }
        *(int *)(temp + 4) = value;
        value = i << 2;
        value += list;
        a = *(int *)value;
        temp = *(int *)(a + 4);
        value = 0xb4ff;
        if (temp <= value) *(int *)(a + 52) = one;
        value = i << 2;
        value += list;
        temp = *(int *)value;
        if (!*(int *)(temp + 52)) goto hide; /* FAKE(goto): preserve the shared control path */
        if (!gViewMode) {
            value = i << 1;
            temp = *(int *)(temp + 4);
            value += i;
            value <<= 2;
            goto depth; /* FAKE(goto): preserve the shared control path */
        }
        value = i << 2;
        value += list;
        a = *(int *)value;
        b = (int)gTerrainView;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        value = *(int *)b;
        temp = *(int *)(a + 72);
        x = temp - value;
        temp = *(int *)(a + 76);
        value = *(int *)(b + 4);
        y = temp - value;
        temp = *(int *)(a + 80);
        value = *(int *)(b + 8);
        x >>= 13;
        y >>= 13;
        z = temp - value;
        z >>= 13;
        temp = __builtin_abs(x);
        value = __builtin_abs(y);
        temp += value;
        value = __builtin_abs(z);
        temp += value;
        value = 0xAFFF;
        if (temp <= value) {
            temp = x * x;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            value = y * y;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            a = z * z;
            __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
            temp += value;
            value = gsLengthRoot(temp + a);
            temp = ((i << 1) + i) << 2;
            DEPTH(temp) = value << 1;
        } else {
            value = ((i << 1) + i) << 2;
            temp = 0x100000;
depth:
            DEPTH(value) = temp;
        }
        value = x << 1;
        vector[0] = value;
        value = y << 1;
        vector[1] = value;
        __asm__("" : : "r"(x), "r"(y)); /* FAKE(asm): preserve load and argument order */
        value = z << 1;
        a = (int)gVelocityMatrix;
        __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
        vector[2] = value;
        gsLoadRotation(a);
        SetTransMatrix((int)gDropMatrix);
        value = (i << 1) + i;
        z = value << 2;
        b = (int)gInputScreenX;
        a = (int)vector;
        __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
        projectSoundPosition(a, z + b);
        value = *(u16 *)((int)gInputScreenY + z);
        temp = value + offset;
        value = DEPTH(z);
        *(u16 *)((int)gInputScreenY + z) = temp;
        if (value > 8192) {
            value = temp + 1023;
            if ((u16)value >= 2047) goto hide; /* FAKE(goto): preserve the shared control path */
            value = *(u16 *)((int)gInputScreenX + z);
            if ((u16)(value + 1023) >= 2047) goto hide; /* FAKE(goto): preserve the shared control path */
            VISIBLE(z) = one;
        } else {
            value = ((i << 1) + i) << 2;
            VISIBLE(value) = one;
        }
        continue;
hide:
        value = ((i << 1) + i) << 2;
        VISIBLE(value) = 0;
    } while (++i < 64);
}
