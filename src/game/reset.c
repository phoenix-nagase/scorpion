#include "flight_object.h"

extern int gWingmanEnabled;

void resetMissionObjects(void) {
    int i;
    for (i = 2; i < 64; i++) {
        gFlightObjects[i]->active = 0;
    }
    if (gWingmanEnabled) {
        gFlightObjects[1]->active = 23;
        gFlightObjects[1]->field34 = 1;
        gFlightObjects[1]->state = 0;
    }
}

void clearTransientObjects(void) {
    int i;
    for (i = 1; i < 64; i++) {
        if (gFlightObjects[i]->active == 16 || gFlightObjects[i]->active == 19 || gFlightObjects[i]->active == 24) {
            gFlightObjects[i]->active = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        if (gSmallObjects[i].active == 1) {
            gSmallObjects[i].active = 0;
        }
    }
}
