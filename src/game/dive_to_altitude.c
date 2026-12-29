#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);
extern int gPilotPitchLimits[][9];

int diveToAltitude(Pilot *obj, int amount) {
    int rate = gPilotPitchRates[obj->model][0];
    int limit;

    switch (obj->turn) {
    case 0:
        {
            /* FAKE(asm): preserve the original register allocation */
            register int y __asm__("$2") = obj->y;
            obj->targetY = y + (amount << 12);
        }
        obj->dPitch = -rate;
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
        /* FAKE(expr): reread altitude for the second bound. */
        if (obj->y < -8192000 && *(volatile int *)&obj->y < obj->targetY)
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
