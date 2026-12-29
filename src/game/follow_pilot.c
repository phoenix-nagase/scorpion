#include "pilot.h"

int horizontalDistance(int *, int *);
int followAltitude(Pilot *, Pilot *);
int levelPilot(Pilot *);

int followPilot(Pilot *obj, Pilot *target) {
    int amount, divisor, dist;
    switch (obj->state) {
    case 0:
        amount = abs(obj->y - target->y);
        if (amount < 0)
            amount += 4095;
        amount >>= 12;
        if (amount <= 256)
            return 2;
        dist = horizontalDistance(&obj->x, &target->x);
        divisor = 5;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        if (amount <= dist / divisor)
            return 2;
        obj->state++;
        /* fall through */
    case 1:
        if (!followAltitude(obj, target))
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
