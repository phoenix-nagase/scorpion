#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    u8 pad1C[0x28];
    int health, x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0x34];
    int homeX, homeY, homeZ;
    u8 padA8[0x64];
    int state, field110, phase, step;
    u8 pad11C[0x1C];
    int timer;
} AttackObject;

extern void clearOutsideRange(AttackObject *, int);
extern int biosRand(void);

void updateRotatingObject(AttackObject *obj) {
    /* FAKE(asm): reuse the quotient and divisor registers */
    register int seed __asm__("$2");
    register int divisor __asm__("$3");
    switch (obj->step) {
    case 0:
        seed = biosRand();
        divisor = 72;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */
        seed /= divisor;
        divisor = 30;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */
        divisor = seed % divisor;
        obj->timer = divisor * 15 + 150;
        obj->health = 0;
        obj->step++;
        break;
    case 1:
        if (--obj->timer == 0) obj->step--;
        if (obj->timer < 90) obj->yaw += 0x1000;
        clearOutsideRange(obj, 0xFF00000);
        break;
    }
}
