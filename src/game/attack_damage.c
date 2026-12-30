#include "types.h"

typedef struct {
    int pad00[9], model, id, pad2C, active, pad34[3], flags, health;
    int x, y, z, pad54[48], state, pad118[8], timer;
} DamageObject;

int biosRand(void);
void queuePositionedSound(int *, int);
void createTrail(int *, int);
void createDebris(DamageObject *, int);
void createMovingObjectGlow(DamageObject *);
void createVerticalObjectGlow(DamageObject *);
void resetAttackTimer(DamageObject *);
void clearOutsideRange(DamageObject *, int);
void createMovingGlow(int, int, int);
void createTimedGlow(int, int, int, int);

void updateAttackDamage(DamageObject *arg) {
    int pos[4];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int scale __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register DamageObject *obj __asm__("$19") = arg; /* FAKE(asm): preserve register allocation */
    register int factor __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int half __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int range __asm__("$20"); /* FAKE(asm): preserve register allocation */

    switch (obj->state) {
    case 0:
        queuePositionedSound(&obj->x, 5);
        obj->timer = 0;
        obj->state++;
        break;
    case 1:
        value = obj->timer;
        half = value + 1;
        obj->timer = half;
        if (half < 60) {
            if (!(half & 1))
                break;
            range = half << 3;
            if (range > 128)
                range = 128;
            value = biosRand();
            factor = 32768;
            scale = factor / range;
            value /= scale;
            tmp = value % range;
            half = range >> 1;
            pos[0] = ((tmp - half) << 12) + obj->x;
            value = biosRand();
            factor /= half;
            value /= factor;
            tmp = value % half;
            pos[1] = obj->y - (tmp << 12);
            value = biosRand();
            value /= scale;
            tmp = value % range;
            pos[2] = ((tmp - half) << 12) + obj->z;
            createTrail(pos, 4096);
            if (obj->timer < 8)
                createDebris(obj, 1);
            if (obj->timer == 44)
                createMovingObjectGlow(obj);
        } else {
            resetAttackTimer(obj);
            obj->state++;
            obj->timer = 113;
        }
        break;
    case 2:
        clearOutsideRange(obj, 0xFF00000);
        value = obj->timer;
        tmp = value - 1;
        obj->timer = tmp;
        if (tmp & 15)
            break;
        value = tmp < 33;
        if (!value) {
            register int shift __asm__("$5"); /* FAKE(asm): preserve register allocation */
            register int x __asm__("$4"); /* FAKE(asm): preserve register allocation */
            register int z __asm__("$6"); /* FAKE(asm): preserve register allocation */
            value = obj->y;
            x = obj->x;
            z = obj->z;
            __asm__("" : "=r"(z) : "0"(z), "r"(x), "r"(value) : "$5"); /* FAKE(asm): preserve load and argument order */
            shift = -65536;
            createMovingGlow(x, value + shift, z);
        }
        else
            createTimedGlow(obj->x, obj->y - 65536, obj->z, obj->timer + 64);
        if (!obj->timer && !obj->id)
            obj->active = 0;
    }
}
