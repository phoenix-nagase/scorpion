#include "types.h"
typedef struct { u8 pad00[0x48]; int x, y, z; } OpponentPosition;

void getAimAngles(int *, int *, int *);
int opponentDistance(OpponentPosition *, OpponentPosition *);
int abs(int);

int headOnOpponent(OpponentPosition *obj, OpponentPosition *enemy) {
    int angles[2];
    int *ours, *theirs;
    int distance = opponentDistance(obj, enemy);
    if ((unsigned)(distance - 1024) <= 0x2400) {
        theirs = &enemy->x;
        ours = &obj->x;
        getAimAngles(theirs, ours, angles);
        if (abs(angles[0]) >= 128 || abs(angles[1]) <= 0x780)
            return 0;
        getAimAngles(ours, theirs, angles);
        if (abs(angles[0]) >= 128 || abs(angles[1]) >= 128)
            return 0;
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        return 1;
    }
    return 0;
}
