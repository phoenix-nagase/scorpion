#include "escort.h"

int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int horizontalDistance(int *, int *);
int levelPilot(Escort *);
int doMissionActionThree(Escort *);
int doMissionActionSeven(Escort *);

int rejoinEscortPair(Escort *obj) {
    int result;
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        result = updateTracking(obj, gFlightObjects[obj->a]);
        prepareTracking(obj, gFlightObjects[obj->a]);
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) < 0x5000) {
            obj->current = doMissionActionSeven;
            obj->last = doMissionActionSeven;
        }
    } else {
        result = levelPilot(obj);
        if (result & 2) {
            obj->a = obj->b;
            obj->current = doMissionActionThree;
            obj->last = doMissionActionThree;
        }
    }
    return result | 1;
}
