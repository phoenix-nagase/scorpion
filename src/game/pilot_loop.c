#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);

void advancePilot(Pilot *);

int pilotLoop(Pilot *obj) {
    int pitch = gPilotPitchRates[obj->model][0];
    obj->mode = 2;
    obj->speed = 4096;
    obj->y -= 0x2000;
    advancePilot(obj);
    advancePilot(obj);
    switch (obj->state) {
    case 0:
        obj->dPitch = pitch / 4;
        obj->pitchTimer = pitch * 8;
        obj->state++;
        /* fall through */
    case 1:
        if (obj->pitch < 0x82000) {
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            if (obj->dPitch < obj->pitchTimer)
                obj->dPitch += 512;
            break;
        }
        obj->pitchTimer = 90;
        obj->dPitch = 0;
        obj->state++;
        /* fall through */
    case 2:
        if (--obj->pitchTimer)
            break;
        obj->dPitch = -pitch * 2;
        obj->state++;
        /* fall through */
    case 3:
        if (obj->pitch < 0xB4000) {
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            return 0;
        }
        obj->pitch = 0;
        obj->roll = 0;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->dPitch = 0;
        obj->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    default:
        obj->state = 0;
    }
    return 0;
}
