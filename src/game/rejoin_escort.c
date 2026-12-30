#include "escort.h"

int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int horizontalDistance(int *, int *);
int levelPilot(Escort *);
int trackOpponent(Escort *);
int doMissionActionFive(Escort *);

int rejoinEscort(Escort *obj) {
    int result;
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        result = updateTracking(obj, gFlightObjects[obj->a]);
        prepareTracking(obj, gFlightObjects[obj->a]);
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) < 0x5000) {
            obj->current = doMissionActionFive;
            obj->last = doMissionActionFive;
        }
    } else {
        result = levelPilot(obj);
        if (result & 2) {

            obj->current = trackOpponent;
            obj->last = trackOpponent;
        }
    }
    return result | 1;
}
