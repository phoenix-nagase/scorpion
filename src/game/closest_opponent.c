#include "types.h"

typedef struct {
    int type;
    u8 pad4[0x14];
    int target, field1C, field20, model, field28, field2C, active;
    int field34, field38, busy, field40, health, x, y, z;
} Candidate;
extern Candidate *gFlightObjects[];
extern int opponentDistance(Candidate *, Candidate *);
extern int gDifficulty;

int findClosestOpponent(Candidate *src, int *out) {
    /* FAKE(asm): preserve the original register allocation */
    register Candidate **entry __asm__("$16");
    register int i __asm__("$17");
    register int best __asm__("$18");
    register Candidate *obj __asm__("$19");
    register int side __asm__("$20");
    register int *id __asm__("$21");
    register Candidate **list __asm__("$22");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register Candidate *other __asm__("$5");

    obj = src;
    id = out;
    __asm__("" : "=r"(obj), "=r"(id) : "0"(obj), "1"(id)); /* FAKE(asm): preserve load and argument order */
    *id = -1;
    value = obj->type;
    best = 0x100000;
    __asm__("" : "=r"(best) : "0"(best)); /* FAKE(asm): preserve load and argument order */
    best |= 1;
    if (!value) {
        side = 1;
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = obj->type;
        if (temp != 1) return best;
        side = 0;
    }
    i = 0;
    list = gFlightObjects;
    __asm__("" : "=r"(list) : "0"(list)); /* FAKE(asm): preserve load and argument order */
    do {
        value = i << 2;
        entry = (Candidate **)(value + (int)list);
        other = *entry;
        if (!other->active || other->health <= 0 || other->type != side || other->model >= 32) continue;
        {
            /* FAKE(asm): keep the distance in the argument register */
            register int distance __asm__("$4");
            distance = opponentDistance(obj, other);
            __asm__("" : "=r"(distance) : "0"(distance)); /* FAKE(asm): preserve load and argument order */
            temp = (*entry)->model;
            if ((unsigned)(temp - 5) < 2 || temp == 7 || temp == 19) {
                switch (gDifficulty) {
                case 0: break;
                case 1: if (distance > 0x4000) continue; break;
                case 2: if (distance > 0x2000) continue; break;
                }
            }
            if (distance < best) {
                *id = i;
                best = distance;
            }
        }
    } while (++i < 64);
    return best;
}
