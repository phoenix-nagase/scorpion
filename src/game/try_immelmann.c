#include "pilot.h"
int climbPilot(Pilot *);

int tryImmelmann(Pilot *obj) {
    switch (obj->state) {
    case 0:
        if (obj->y <= -81920000)
            return 2;
        obj->state++;
        /* fall through */
    case 1:
        if (!climbPilot(obj))
            return 0;
        obj->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    default:
        obj->state = 0;
    }
    return 0;
}
