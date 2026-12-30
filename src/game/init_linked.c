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
int findFreeObject(void);
void clearOutsideRange(ImpactEffect *, int);
void createLinkedBurst(ImpactEffect *, int);

#define PART (*(ImpactEffect *)((char *)gObjects + offset))

void initLinkedEffect(ImpactEffect *obj) {
    int padding[4]; /* FAKE(pad): preserve local frame */
    register int shift __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int tmp __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int slot __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int two __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$2"); /* FAKE(asm): preserve register allocation */

    switch (obj->state) {
    case 0:
        i = 0;
        obj->timer = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = obj->state;
        two = 2;
        obj->state = value + 1;
loop:
        tmp = obj->side ? 1 : 2;
        __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): preserve load and argument order */
        value = i < tmp;
        if (!value)
            break;
        {
            slot = findFreeObject();
            __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
            if (slot < 0)
                goto next; /* FAKE(goto): retain shared dispatch tails. */
            offset = slot * 412;
            PART.active = 17;
            PART.phase = two;
            PART.state = 0;
            tmp = obj->index;
            PART.type = two;
            PART.visible = 0;
            PART.flags = 0;
            PART.timer = tmp;
            PART.model = 67;
            PART.x = obj->x;
            PART.y = obj->y;
            tmp = obj->side;
            __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
            shift = 0x1780000;
            if (tmp == 1) goto positive; /* FAKE(goto): retain shared dispatch tails. */
            if (tmp == two) goto negative; /* FAKE(goto): retain shared dispatch tails. */
            goto pair; /* FAKE(goto): retain shared dispatch tails. */
positive:
            {
                value = slot * 103;
                tmp = obj->z;
                __asm__("" : "=r"(value) : "0"(value), "r"(tmp)); /* FAKE(asm): preserve load and argument order */
                value <<= 2;
                PART.z = tmp + shift;
                PART.yaw = 0xB4000;
                PART.frame = 12;
                goto flat; /* FAKE(goto): retain shared dispatch tails. */
            }
negative:
            {
                value = slot * 103;
                tmp = obj->z;
                __asm__("" : "=r"(value) : "0"(value), "r"(tmp)); /* FAKE(asm): preserve load and argument order */
                value <<= 2;
                shift = -0x1780000;
                PART.z = tmp + shift;
                PART.yaw = 0;
                PART.frame = 12;
                goto flat; /* FAKE(goto): retain shared dispatch tails. */
            }
pair:
            {
                tmp = (slot * 13) << 3;
                value = i * 0x2F00000;
                shift = -0x1780000;
                value += shift;
                shift = obj->z;
                __asm__("" : "=r"(tmp) : "0"(tmp), "r"(shift)); /* FAKE(asm): preserve load and argument order */
                tmp = (tmp - slot) << 2;
                (*(ImpactEffect *)((char *)gObjects + tmp)).yaw = 0;
                (*(ImpactEffect *)((char *)gObjects + tmp)).z = value + shift;
                (*(ImpactEffect *)((char *)gObjects + tmp)).frame = 13;
            }
flat:
            gObjects[slot].roll = 0;
            gObjects[slot].pitch = 0;
next:
            i++;
            goto loop; /* FAKE(goto): retain shared dispatch tails. */
        }
        break;
    case 1:
        if (obj->health <= 0) {
            obj->timer = 0;
            obj->state++;
        } else
            clearOutsideRange(obj, 0xB000000);
        break;
    case 2:
        createLinkedBurst(obj, 320);
        if (++obj->timer < 21)
            break;
        i = findFreeObject();
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        if (i >= 0) {
            offset = i * 412;
            PART.active = 17;
            PART.x = obj->x;
            PART.y = obj->y;
            PART.z = obj->z + 0xC00000;
            PART.state = 0;
            PART.pitch = PART.yaw = PART.roll = 0;
            __asm__ volatile("" : : : "$3"); /* FAKE(asm): preserve load and argument order */
            PART.phase = 1;
            PART.side = 1;
        }
        obj->phase = 1;
        value = obj->z;
        obj->state = 0;
        __asm__ volatile("" : : : "$3", "memory"); /* FAKE(asm): reload object fields */
        tmp = -0xC00000;
        obj->side = 0;
        obj->z = value + tmp;
    }
}
