#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);
extern int gPilotPitchLimits[][9];

int climbToAltitude(Pilot *obj, int amount) {
    int rate = gPilotPitchRates[obj->model][0];
    int limit;

    switch (obj->turn) {
    case 0:
        obj->targetY = obj->y - (amount << 12);
        obj->dPitch = rate;
        obj->turn++;
        /* fall through */
    case 1:
        limit = gPilotPitchLimits[obj->model][0];
        if (obj->pitch < limit << 12 || obj->pitch > (360 - limit) << 12) {
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
        } else {
            obj->dPitch = 0;
        }
        if (obj->y > -81920000 && obj->y > obj->targetY)
            return 0;
        obj->dPitch = 0;
        obj->turn = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    default:
        obj->turn = 0;
    }
    return 0;
}
