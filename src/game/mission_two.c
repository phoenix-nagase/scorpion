#include "escort.h"

int flyToWaypoint(Escort *, int *);

int doMissionActionTwo(Escort *obj) {
    int point[50];
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int *ptr __asm__("$5");

    point[0] = obj->a;
    point[1] = obj->b;
    value = obj->c;
    ptr = point;
    point[2] = value;
    value = flyToWaypoint(obj, ptr);
    return value | 1;
}
