#include "types.h"

extern int gMissionSlot, gSelectedWingman, *gSecondFlightObject;
extern void configureMissionObject(int *, int, int);

void initWingman(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int *obj __asm__("$3");
    register int *entry __asm__("$4");
    register int id __asm__("$5");
    register int slot __asm__("$6");

    value = gSelectedWingman;
    if (value < 0) {
        obj = gSecondFlightObject;
        if (obj[12] && obj[9] < 16 && !obj[0]) obj[12] = 0;
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        entry = gSecondFlightObject;
        id = gSelectedWingman;
        slot = gMissionSlot;
        configureMissionObject(entry, id, slot);
    }
}
