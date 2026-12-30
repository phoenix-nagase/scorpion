#include "types.h"

extern int gObjectActive[], gObjectNearby[], gObjectTransforms[], gObjectZ[], gPlayerFlights[];

#define FIELD(array) (*(int *)((int)(array) + offset))

void markNearbyObjects(int player) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int offset __asm__("$4");
    register int i __asm__("$5");
    register int *obj __asm__("$6");
    register int radius __asm__("$7");
    register int flag __asm__("$8");

    value = player * 968;
    temp = (int)gPlayerFlights;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    obj = (int *)(value + temp);
    i = 0;
    radius = 0x9FFFFFF;
    flag = 1;
    __asm__("" : "=r"(radius) : "0"(radius)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i * 7;
        temp = value * 7;
        offset = temp << 3;
        value = FIELD(gObjectActive);
        i++;
        if (!value || FIELD(gObjectNearby)) continue;
        value = FIELD(gObjectTransforms);
        temp = obj[18];
        value -= temp;
        if (__builtin_abs(value) > radius) continue;
        value = FIELD(gObjectZ);
        temp = obj[20];
        value -= temp;
        if (__builtin_abs(value) > radius) continue;
        FIELD(gObjectNearby) = flag;
    } while (i < 63);
}
