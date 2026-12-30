#include "types.h"
typedef struct { u8 pad00[0x48]; int x, y, z; } OpponentPosition;

extern void getAimAngles(int *, int *, int *);
extern int abs(int);

int checkOpponentAngle(OpponentPosition *obj, OpponentPosition *enemy) {
    int angles[2];
    /* FAKE(asm): preserve the original register allocation */
    register int *ours __asm__("$17") = &obj->x;
    register int *theirs __asm__("$16") = &enemy->x;

    getAimAngles(ours, theirs, angles);
    if ((unsigned)(abs(angles[1]) - 128) <= 0x580) return 0;
    getAimAngles(theirs, ours, angles);
    if (abs(angles[1]) >= 128) return 0;
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    return 1;
}
