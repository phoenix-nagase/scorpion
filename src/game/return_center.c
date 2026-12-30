#include "escort.h"

int horizontalDistance(int *, int *);
int flyToWaypoint(Escort *, int *);
int waitOnePilotFrame(Escort *);

int returnToCenter(Escort *obj) {
    int pos[50];
    int result, distance, arrived;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    arrived = 0;

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    pos[0] = 0;
    pos[1] = 0;
    pos[2] = 0;
    __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
    result = flyToWaypoint(obj, pos);
    distance = horizontalDistance(&obj->x, pos);
    if (distance <= 65535 && (result & 2)) {
        obj->maneuver = waitOnePilotFrame;
        arrived = 1;
    } else if (distance > 0x14000 && (result & 2)) {
        obj->mode = 1;
    }
    result &= ~2;
    if (arrived)
        result |= 2;
    return result | 1;
}
