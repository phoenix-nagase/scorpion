#include "flight_object.h"

extern int gDifficulty;
extern int gNearestThreat;

void findNearestThreat(void) {
    int i;
    int nearest = -1;
    int distance = 0x7FFF;
    for (i = 1; i < 64; i++) {
        gFlightObjects[i]->flags &= 0xFFFF0000;
        if (gFlightObjects[i]->type == 1 && gFlightObjects[i]->active && gFlightObjects[i]->health > 0) {
            gFlightObjects[i]->flags |= 1;
            if (gFlightObjects[i]->distance < 0x2800) {
                gFlightObjects[i]->flags |= 2;
            }
            if (gFlightObjects[i]->distance <= distance && gFlightObjects[i]->model < 32) {
                if (gFlightObjects[i]->model == 5 || gFlightObjects[i]->model == 6 ||
                    gFlightObjects[i]->model == 7 || gFlightObjects[i]->model == 19) {
                    switch (gDifficulty) {
                    case 0: break;
                    case 1:
                        if (gFlightObjects[i]->distance > 0x4000) continue;
                        break;
                    case 2:
                        if (gFlightObjects[i]->distance > 0x2000) continue;
                        break;
                    }
                }
                distance = gFlightObjects[i]->distance;
                nearest = i;
            }
        }
    }
    gNearestThreat = nearest;
}
