#include "types.h"
extern int atanQ12(int);

void getViewAngles(int *src, int *target, int *result) {
    volatile int pad[16]; /* FAKE(pad): retain the original frame */
    /* FAKE(asm): preserve the original register allocation */
    register int z __asm__("$16");
    register int x __asm__("$17");
    register int *out __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int y __asm__("$6");

    value = src[0];
    x = value >> 12;
    value = src[1];
    out = result;
    y = value >> 12;
    value = target[1];
    y -= value >> 12;
    value = src[2];
    temp = target[0];
    z = value >> 12;
    value = target[2];
    temp >>= 12;
    value >>= 12;
    z -= value;
    x = temp - x;
    if (!z) z = 1;
    a = y << 12;
    value = atanQ12(a / z);
    out[0] = value;
    if (z < 0) out[0] = -value;
    a = x << 12;
    value = -atanQ12(a / z);
    out[1] = value;
    if (z >= 0) {
        if (x >= 0) value += 2048;
        else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = out[1] - 2048;
        }
        out[1] = value;
    }
}
