#include "pilot.h"
int findOpponent(Pilot *, int *);
void getAimAngles(int *, int *, int *);

int doManeuverFour(Pilot *obj) {
    int angles[2], target[2], result;

    findOpponent(obj, target);
    if (target[0] >= 0) {
        Pilot *enemy = gFlightObjects[target[0]];
        __asm__("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        getAimAngles(&obj->x, &enemy->x, angles);
        obj->yaw += angles[1] * 360;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->y = gFlightObjects[target[0]]->y;
        result = 6;
    } else {
        result = 2;
    }
    return result;
}
