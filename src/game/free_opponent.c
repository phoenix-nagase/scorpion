#include "types.h"

typedef struct {
    int type;
    u8 pad4[0x14];
    int target, field1C, field20, model, field28, field2C, active;
    int field34, field38, busy, field40, health, x, y, z;
} Candidate;
extern Candidate *gFlightObjects[];
extern int opponentDistance(Candidate *, Candidate *);
extern int isTargetSaturated(int);

int selectFreeOpponent(Candidate *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int dist __asm__("$17");
    register Candidate *obj __asm__("$18");
    register int side __asm__("$19");
    register Candidate **list __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register Candidate *other __asm__("$5");

    obj = src;
    value = obj->target;
    if (value >= 0) {
        other = gFlightObjects[value];
        if (other->health > 0) return opponentDistance(src, other);
    }
    value = obj->type;
    if (!value) {
        side = 1;
        goto scan; /* FAKE(goto): retain the shared branch target */
    } else {
        value = 1;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = obj->type;
        side = 0;
        if (temp == value) goto scan; /* FAKE(goto): retain the shared branch target */
        return -1;
    }
found:
    obj->target = i;
    return dist;
scan:
    i = 0;
    list = gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        value += (int)list;
        other = *(Candidate **)value;
        if (!other->active || other->health <= 0 || other->type != side || other->model >= 32) continue;
        if (other->busy) continue;
        dist = opponentDistance(obj, other);
        if (dist < 0xB500 && !isTargetSaturated(i)) {
            goto found; /* FAKE(goto): retain the shared branch target */
        }
    } while (++i < 64);
    return -1;
}
