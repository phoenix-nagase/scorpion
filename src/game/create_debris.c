#include "effect.h"

typedef struct { u8 pad[0x48]; int x, y, z; } DebrisSource;
extern Effect gEffects[];
extern int findFreeEffect(void), biosRand(void);
#define CURRENT (*(Effect *)((char *)gEffects + offset))

void createDebris(DebrisSource *src, int amount) {
    /* FAKE(asm): preserve the original register allocation */
    register int offset __asm__("$16");
    register DebrisSource *obj __asm__("$17") = src;
    register int range __asm__("$17");
    register int divisor __asm__("$18");
    register int maximum __asm__("$19");
    register int strength __asm__("$20") = amount;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int half __asm__("$4");

    value = findFreeEffect();
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if (value < 0) return;
    offset = value * 164;
    CURRENT.active = 5;
    CURRENT.firstFrame = 0;
    CURRENT.x = obj->x;
    CURRENT.y = obj->y;
    CURRENT.z = obj->z;
    strength += 2;
    value = biosRand();
    range = strength << 2;
    maximum = 32768;
    divisor = maximum / range;
    value /= divisor;
    temp = value % range;
    temp -= strength;
    CURRENT.dx = temp << 12;
    value = biosRand();
    value /= divisor;
    temp = value % range;
    temp -= strength;
    CURRENT.dz = temp << 12;
    range += 16;
    value = biosRand();
    half = strength >> 1;
    temp = half << 12;
    maximum /= temp;
    value /= maximum;
    temp = value % half;
    value = (int)gEffects;
    temp -= range;
    CURRENT.dy = temp << 12;
    range = offset + value;
    biosRand();
    value = strength << 10;
    ((Effect *)range)->scaleY = value;
    CURRENT.scaleX = value;
}
