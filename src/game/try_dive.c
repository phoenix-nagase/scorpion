#include "pilot.h"
int diveToAltitude(Pilot *, int);
int levelPilot(Pilot *);

int tryDive(Pilot *obj, int amount) {
    switch (obj->state) {
    case 0:
        if (obj->y >= -8192000)
            return 2;
        if (abs(-8192000 - obj->y) / 4096 < amount) {
                amount = abs(-8192000 - obj->y);
                if (amount < 0)
                    amount += 4095;
                amount >>= 12;
            }
        obj->state++;
        /* fall through */
    case 1:
        if (!diveToAltitude(obj, amount))
            return 0;
        obj->state++;
        break;
    case 2:
        if (!levelPilot(obj))
            return 0;
        obj->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    default:
        obj->state = 0;
    }
    return 0;
}
