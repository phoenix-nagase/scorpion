#include "escort.h"

int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int levelPilot(Escort *);
int trackOpponent(Escort *);
int doMissionActionThree(Escort *);

int doMissionActionThree(Escort *obj) {
    int result;

    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0 &&
        gFlightObjects[obj->a]->model < 32) {
        result = updateTracking(obj, gFlightObjects[obj->a]);
        prepareTracking(obj, gFlightObjects[obj->a]);
        return result | 1;
    }
    if (levelPilot(obj) & 2) {
        obj->current = trackOpponent;
        obj->last = trackOpponent;
        return 3;
    }
    return 1;
}
