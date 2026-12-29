#include "effect.h"

typedef struct { u8 pad[0x48]; int x, y, z; } DebrisSource;
extern Effect gEffects[];
extern int findFreeEffect(void), biosRand(void);
#define CURRENT (*(Effect *)((char *)gEffects + offset))

void scatterDebris(DebrisSource *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register int range __asm__("$17");
    register int divisor __asm__("$18");
    register DebrisSource *obj __asm__("$19") = src;
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = findFreeEffect();
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if (value < 0) return;
    offset = value * 164;
    CURRENT.active = 5;
    CURRENT.step = 1;
    CURRENT.firstFrame = 0;
    divisor = 81;
    value = biosRand();
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
    value /= divisor;
    range = 400;
    __asm__("" : "=r"(range) : "0"(range)); /* FAKE(asm): preserve load and argument order */
    temp = value % range;
    value = obj->x;
    temp -= 200;
    temp <<= 12;
    temp += value;
    CURRENT.x = temp;
    CURRENT.y = obj->y;
    value = biosRand();
    value /= divisor;
    temp = value % range;
    value = obj->z;
    temp -= 200;
    temp <<= 12;
    temp += value;
    CURRENT.z = temp;
}
