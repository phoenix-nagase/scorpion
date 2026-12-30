#include "escort.h"

int horizontalDistance(int *, int *);
int findOpponent(Escort *, int *);
int doManeuverFour(Escort *);
int flyToWaypoint(Escort *, int *);

int prepareMissionActionTwo(Escort *obj) {
    int pos[50], target;
    int result, distance;
    pos[0] = obj->a;
    pos[1] = obj->b;
    pos[2] = obj->c;
    result = flyToWaypoint(obj, pos);
    distance = horizontalDistance(&obj->x, pos);
    if (distance < 0x2000 && findOpponent(obj, &target) > 0xC000) {
        obj->x = obj->a;
        obj->y = obj->b;
        obj->z = obj->c;
        obj->pitch = 0;
        obj->roll = 0;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        {
            register int saved __asm__("$2") = obj->roll; /* FAKE(asm): preserve register allocation */
            __asm__("" : "=r"(saved) : "0"(saved) : "memory"); /* FAKE(asm): reload object fields */
            obj->status = 0;
            obj->stateA = 0;
            obj->stateB = 0;
            obj->stateC = 0;
            obj->stateD = 0;
            obj->stateE = 0;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            result = 0;
            __asm__("" : "=r"(saved) : "0"(saved), "r"(result)); /* FAKE(asm): preserve load and argument order */
            obj->savedRoll = saved;
        }
        obj->maneuver = doManeuverFour;
    } else {
        if (distance > 0x4000)
            obj->mode = 1;
        result |= 1;
    }
    return result;
}
