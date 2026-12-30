#include "types.h"

typedef struct {
    int type;
    u8 pad4[0x14];
    int target, field1C, field20, model, field28, field2C, active;
    int field34, field38, busy, field40, health, x, y, z;
} Candidate;
extern Candidate *gFlightObjects[];
extern int opponentDistance(Candidate *, Candidate *);

int nearestEnemyDistance(Candidate *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int i __asm__("$16");
    register int best __asm__("$17");
    register Candidate *obj __asm__("$18");
    register int side __asm__("$19");
    register Candidate **list __asm__("$20");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register Candidate *other __asm__("$5");

    obj = src;
    best = 0x100001;
    i = 0;
    list = gFlightObjects;
    side = 1;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        other = *(Candidate **)(value + (int)list);
        value = other->active;
        i++;
        if (!value || other->health <= 0 || other->type != side) continue;
        temp = opponentDistance(obj, other);
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        if (temp < best) best = temp;
    } while (i < 64);
    return best;
}
