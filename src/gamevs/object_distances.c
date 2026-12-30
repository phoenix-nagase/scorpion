#include "types.h"

extern int gPlayerFlightX, gPlayerFlightY, gPlayerFlightZ;
extern int *gFlightObjects[];
extern int gsLengthRoot(int);

void updateObjectDistances(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16") = 1;
    register int **list __asm__("$17") = gFlightObjects;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int z __asm__("$4");
    register int y __asm__("$5");
    register int x __asm__("$6");
    register int *obj __asm__("$4");

    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        obj = list[i];
        if (!obj[12]) continue;
        temp = gPlayerFlightX;
        value = obj[18];
        x = temp - value;
        if (x < 0) x += 4095;
        value = (int)list[i];
        temp = gPlayerFlightY;
        value = ((int *)value)[19];
        y = temp - value;
        x >>= 12;
        if (y < 0) y += 4095;
        value = (int)list[i];
        temp = gPlayerFlightZ;
        value = ((int *)value)[20];
        z = temp - value;
        y >>= 12;
        if (z < 0) z += 4095;
        z >>= 12;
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
            z *= z;
            __asm__("nop" : "=r"(z) : "0"(z)); /* FAKE(asm): retain padding after mflo */
            temp += value;
            value = gsLengthRoot(temp + z);
            temp = (int)list[i];
            ((int *)temp)[1] = value;
        } else {
            value = i << 2;
            temp = *(int *)(value + (int)list);
            ((int *)temp)[1] = 0x100000;
        }
    } while (++i < 65);
}
