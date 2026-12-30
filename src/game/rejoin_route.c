#include "escort.h"

int updateTracking(Escort *, Escort *);
void prepareTracking(Escort *, Escort *);
int horizontalDistance(int *, int *);
int levelPilot(Escort *);
int doMissionActionSix(Escort *);

int rejoinMissionRoute(Escort *obj) {
    int result;
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        result = updateTracking(obj, gFlightObjects[obj->a]);
        prepareTracking(obj, gFlightObjects[obj->a]);
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) < 0x5000) {
            obj->current = doMissionActionSix;
            obj->last = doMissionActionSix;
        }
    } else {
        result = levelPilot(obj);
        if (result & 2) {

            obj->current = doMissionActionSix;
            obj->last = doMissionActionSix;
        }
    }
    return result | 1;
}
