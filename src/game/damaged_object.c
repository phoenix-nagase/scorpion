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
extern u8 gGroundBehaviors[][2];

void updateDamagedObject(DamageObject *arg) {
    int pos[4];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int scale __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register DamageObject *obj __asm__("$17") = arg; /* FAKE(asm): preserve register allocation */
    register int range __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int half __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int limit __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int check __asm__("$4"); /* FAKE(asm): preserve register allocation */

    value = obj->flags;
    limit = ((value & 0xF00) >> 1) + 128;
    range = value & 0xF000;

    switch (obj->state) {
    case 0:
        queuePositionedSound(&obj->x, 5);
        obj->timer = 0;
        obj->state++;
        break;
    case 1:
        value = obj->timer;
        tmp = value + 1;
        obj->timer = tmp;
        if (tmp < 60) {
            range = limit >> 4;
            range *= tmp;
            __asm__("nop\n\tnop" : "=r"(range) : "0"(range)); /* FAKE(asm): retain padding after mflo */
            if (range > limit)
                range = limit;
            half = range >> 1;
            value = biosRand();
            tmp = 32768;
            scale = tmp / range;
            value /= scale;
            tmp = value % range;
            pos[0] = ((tmp - half) << 12) + obj->x;
            if (gGroundBehaviors[obj->model - 32][1]) {
                value = biosRand();
                value /= scale;
                tmp = value % range;
                pos[1] = ((tmp - half) << 12) + obj->y;
            } else {
                value = biosRand();
                tmp = 32768;
                tmp /= half;
                value /= tmp;
                tmp = value % half;
                pos[1] = obj->y - (tmp << 12);
            }
            value = biosRand();
            check = 32768;
            tmp = check / range;
            value /= tmp;
            tmp = value % range;
            pos[2] = ((tmp - half) << 12) + obj->z;
            range = limit << 5;
            if (range > check)
                range = 32768;
            createTrail(pos, range);
            if (obj->timer < 8)
                createDebris(obj, limit >> 8);
            if (obj->timer == 44) {
                value = (u8)obj->flags;
                obj->id = value;
                if (!value)
                    obj->model = 67;
                value = obj->flags & 0x8000;
                __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
                if (value)
                    goto vertical; /* FAKE(goto): retain shared dispatch tails. */
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                goto moving; /* FAKE(goto): retain shared dispatch tails. */
            }
        } else {
            resetAttackTimer(obj);
            obj->state++;
            obj->timer = 113;
        }
        break;
    case 2:
        clearOutsideRange(obj, 0xFF00000);
        obj->timer--;
        if (obj->timer & 15)
            break;
        if (range) {
            if (obj->flags & 0x8000) {
vertical:
                createVerticalObjectGlow(obj);
            } else {
moving:
                createMovingObjectGlow(obj);
            }
            break;
        }
        if (obj->timer > 32) {
            register int y __asm__("$5") = obj->y; /* FAKE(asm): preserve register allocation */
            register int x __asm__("$4") = obj->x; /* FAKE(asm): preserve register allocation */
            register int z __asm__("$6") = obj->z; /* FAKE(asm): preserve register allocation */
            __asm__("" : "=r"(z) : "0"(z), "r"(x), "r"(y)); /* FAKE(asm): preserve load and argument order */
            value = limit << 9;
            createMovingGlow(x, y - value, z);
        }
        else
            createTimedGlow(obj->x, obj->y - (limit << 9), obj->z, obj->timer + 64);
        if (!obj->timer && !obj->id)
            obj->active = 0;
    }
}
