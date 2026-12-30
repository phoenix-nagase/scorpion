#include "escort.h"

void getAimAngles(int *, int *, int *);
int abs(int);

int alignedWithOpponent(Escort *obj, Escort *enemy) {
    int angles[2];
    int *ours, *theirs;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    ours = &obj->x;
    theirs = &enemy->x;
    getAimAngles(ours, theirs, angles);
    if ((unsigned)(abs(angles[1]) - 128) <= 0x580)
        return 0;
    getAimAngles(theirs, ours, angles);
    if (abs(angles[1]) >= 128)
        return 0;
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    return 1;
}
