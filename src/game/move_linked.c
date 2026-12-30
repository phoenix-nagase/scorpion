#include "types.h"

typedef struct {
    int type, distance, index, parent, pad10[5];
    int model, frame, pad2C, active, visible, pad38, flags;
    int side, health, x, y, z, pad54[2], pitch, yaw, roll;
    int pad68[41], phase, pad110, state, pad118[8];
    int timer, pad13C, spin, pad144[22];
} ImpactEffect;

extern ImpactEffect gObjects[];
int biosRand(void);
void scatterDebris(ImpactEffect *);
void createTrail(int *, int);
void resetAttackTimer(ImpactEffect *);
void createAlternateTrail(int *, int);

void moveLinkedEffect(ImpactEffect *arg) {
    int pos[4];
    register int *dest __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int size __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register ImpactEffect *target __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register ImpactEffect *obj __asm__("$16") = arg; /* FAKE(asm): preserve register allocation */
    register int z __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int span __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int divisor __asm__("$3"); /* FAKE(asm): preserve register allocation */

    switch (obj->state) {
    case 0:
        obj->frame = 11;
        obj->model = 54;
        obj->state++;
        obj->timer = obj->side * 0x6000;
        value = biosRand();
        divisor = 163;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        value /= divisor;
        divisor = 200;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        value = (value % divisor - 100) * 5;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        obj->spin = (value + (value << 2)) * 2;
        break;
    case 1:
        divisor = obj->y;
        target = obj;
        if (divisor < 0x40000) {
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            divisor = obj->timer;
            value = obj->y;
            divisor += 0x800;
            obj->timer = divisor;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            obj->y = value + divisor;
            obj->roll += obj->spin;
            if (!obj->side)
                obj->pitch -= 196;
        } else {
            obj->state++;
            obj->timer = 4;
            resetAttackTimer(target);
            value = obj->x;
            divisor = -0x100000;
            pos[0] = value + divisor;
            pos[1] = obj->y;
            value = obj->z;
            divisor = -0xC00000;
            z = value + divisor;
            divisor = 0xC00000;
            value += divisor;
            __asm__("" : "=r"(value) : "0"(value) : "$18"); /* FAKE(asm): preserve load and argument order */
            span = 0x200000;
            if (z >= value)
                break;
            pos[2] = z;
            __asm__ volatile("" : : : "memory", "$4"); /* FAKE(asm): reload object fields */
        next:
            {
                createAlternateTrail(pos, 0x8000);
                value = pos[0];
                __asm__("" : "=r"(value) : "0"(value) : "$4"); /* FAKE(asm): preserve load and argument order */
                dest = pos;
                size = 0x8000;
                __asm__("" : "=r"(value) : "0"(value), "r"(dest), "r"(size)); /* FAKE(asm): preserve load and argument order */
                pos[0] = value + span;
                createAlternateTrail(dest, size);
                value = pos[0];
                divisor = -0x200000;
                pos[0] = value + divisor;
                z += 0x160000;
                if (z >= obj->z + 0xC00000)
                    break;
                pos[2] = z;
                goto next; /* FAKE(goto): keep increments local to the loop body. */
            }
        }
        break;
    case 2:
        if (!--obj->timer)
            obj->active = 0;
        break;
    }
}
