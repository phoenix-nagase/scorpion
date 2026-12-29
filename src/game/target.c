#include "flight_object.h"

int isTargetSaturated(int target) {
    int i, count = 0;
    FlightObject *obj;

    if (target == 0) {
        for (i = 1; i < 64; i++) {
            obj = gFlightObjects[i];
            if (obj->active && obj->target == target && obj->type != 2) {
                if (++count >= 2) {
                    return 1;
                }
            }
        }
    } else {
        for (i = 1; i < 64; i++) {
            if (i != target) {
                obj = gFlightObjects[i];
                if (obj->active && obj->target == target) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
