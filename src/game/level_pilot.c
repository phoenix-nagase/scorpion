#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);

int levelPilot(Pilot *obj) {
    int roll = gPilotRollRates[obj->model][0];
    int pitch = gPilotPitchRates[obj->model][0] * 2;
    switch (obj->turn) {
    case 0:
        if ((unsigned)(obj->roll - 1) < 0xB4000)
            obj->dRoll = -roll;
        else if (obj->roll < 0x168000)
            obj->dRoll = roll;
        obj->turn++;
        /* fall through */
    case 1:
        if (obj->roll < roll || obj->roll > 0x168000 - roll) {
            obj->dRoll = 0;
            obj->roll = 0;
            obj->turn++;
            break;
        }
        goto rotate; /* FAKE(goto): share the angle update. */
    case 2:
        if ((unsigned)(obj->pitch - 1) < 0xB4000)
            obj->dPitch = -pitch;
        else if (obj->pitch < 0x168000)
            obj->dPitch = pitch;
        obj->turn++;
        /* fall through */
    case 3:
        if (obj->pitch < pitch || obj->pitch > 0x168000 - pitch) {
            obj->dPitch = 0;
            obj->pitch = 0;
            obj->turn = 0;
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            return 2;
        }
    rotate:
        updateFlightAngles(&obj->pitch, &obj->dPitch);
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        break;
    default:
        obj->turn = 0;
    }
    return 0;
}
