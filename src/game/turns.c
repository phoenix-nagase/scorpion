#include "pilot.h"
int turnManeuver(Pilot *, int, int);

int doManeuverOne(Pilot *obj) {
    int result = 0;
    obj->mode = 4;
    switch (obj->state) {
    case 0:
        obj->timer = 110;
        obj->state++;
        /* fall through */
    case 1:
        if (!--obj->timer)
            obj->state++;
        break;
    case 2:
        if (turnManeuver(obj, 90, 100)) {
            result = 2;
            obj->state = 0;
        }
        obj->y += 0x1800;
        break;
    default:
        obj->state = 0;
    }
    return result | 1;
}

int doManeuverTwo(Pilot *obj) {
    int result = 0;
    obj->mode = 4;
    switch (obj->state) {
    case 0:
        obj->timer = 70;
        obj->state++;
        /* fall through */
    case 1:
        if (!--obj->timer)
            obj->state++;
        break;
    case 2:
        if (turnManeuver(obj, -90, 100)) {
            result = 2;
            obj->state = 0;
        }
        obj->y += 0x1800;
        break;
    default:
        obj->state = 0;
    }
    return result | 1;
}
