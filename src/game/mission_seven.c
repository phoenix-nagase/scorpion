#include "escort.h"

int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int horizontalDistance(int *, int *);
int levelPilot(Escort *);
int doMissionActionThree(Escort *);
int doMissionActionSeven(Escort *);
int doMissionActionFive(Escort *);
int rejoinEscortPair(Escort *);

int doMissionActionSeven(Escort *obj) {
    int result;
    if (gFlightObjects[obj->b]->active && gFlightObjects[obj->b]->health > 0) {
        prepareTracking(obj, gFlightObjects[obj->b]);
        result = updateTracking(obj, gFlightObjects[obj->b]);
    } else {
        result = levelPilot(obj);
        if (result & 2) {
            obj->current = doMissionActionFive;
            obj->last = doMissionActionFive;
            return result | 1;
        }
    }
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) > 0x6000) {
            obj->current = rejoinEscortPair;
            obj->last = rejoinEscortPair;
        }
    } else if (result & 2) {
        obj->a = obj->b;
        obj->current = doMissionActionThree;
        obj->last = doMissionActionThree;
    }
    return result | 1;
}
