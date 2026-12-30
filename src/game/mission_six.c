#include "escort.h"

int horizontalDistance(int *, int *);
int doMissionActionSix(Escort *);
int flyToWaypoint(Escort *, int *);
int rejoinMissionRoute(Escort *);

int doMissionActionSix(Escort *obj) {
    int pos[50], result;
    pos[0] = obj->b;
    pos[1] = 4096;
    pos[2] = obj->c;
    result = flyToWaypoint(obj, pos);
    if (gFlightObjects[obj->a]->active && gFlightObjects[obj->a]->health > 0) {
        obj->target = obj->a;
        obj->mode = 4;
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        if ((result & 2) && horizontalDistance(&obj->x, &gFlightObjects[obj->a]->x) > 0x6000) {
            obj->current = rejoinMissionRoute;
            obj->last = rejoinMissionRoute;
        }
    }
    return result | 1;
}
