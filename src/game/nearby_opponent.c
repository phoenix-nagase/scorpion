#include "types.h"

typedef struct {
    int type;
    u8 pad4[0x14];
    int target, field1C, field20, model, field28, field2C, active;
    int field34, field38, busy, field40, health, x, y, z;
} Candidate;
extern Candidate *gFlightObjects[];
extern int opponentDistance(Candidate *, Candidate *);
extern void getAimAngles(int *, int *, int *);

int findNearbyOpponent(Candidate *src, int *out) {
    int angles[2];
    int point[3];
    volatile int pad[45]; /* FAKE(pad): reserve the original work area */
    /* FAKE(asm): preserve the original register allocation */
    register Candidate **entry __asm__("$16");
    register int i __asm__("$17");
    register Candidate *obj __asm__("$18");
    register int side __asm__("$19");
    register int *id __asm__("$20");
    register Candidate **list __asm__("$21");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register Candidate *other __asm__("$5");
    register int *origin __asm__("$4");
    register int *target __asm__("$5");
    register int *result __asm__("$6");

    obj = src;
    __asm__("" : "=r"(obj) : "0"(obj)); /* FAKE(asm): preserve load and argument order */
    value = obj->type;
    id = out;
    if (!value) {
        side = 1;
        goto scan; /* FAKE(goto): retain the shared branch target */
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = obj->type;
        side = 0;
        if (temp == 1) goto scan; /* FAKE(goto): retain the shared branch target */
        return 0;
    }
found:
    *id = i;
    return 1;
scan:
    i = 0;
    list = gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        entry = (Candidate **)(value + (int)list);
        other = *entry;
        if (!other->active || other->health <= 0 || other->type != side || other->model >= 32) continue;
        value = opponentDistance(obj, other);
        origin = &obj->x;
        if (value > 0x1200) continue;
        point[0] = (*entry)->x;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        point[1] = (*entry)->y;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = (*entry)->z;
        target = point;
        result = angles;
        __asm__("" : "=r"(target), "=r"(result) : "0"(target), "1"(result)); /* FAKE(asm): preserve load and argument order */
        point[2] = value;
        getAimAngles(origin, target, result);
        if (__builtin_abs(angles[1]) > 1536 && __builtin_abs(angles[0]) < 512) {
            goto found; /* FAKE(goto): retain the shared branch target */
        }
    } while (++i < 64);
    return 0;
}
