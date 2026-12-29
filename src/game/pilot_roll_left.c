#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);

int pilotRollLeft(Pilot *obj) {
    int rate = gPilotRollRates[obj->model][0];
    obj->y += 0x400;
    switch (obj->state) {
    case 0:
        obj->dRoll = -(rate * 6144 / 4096);
        __asm__ volatile("" : : "r"(&obj->pitch) : "$5", "memory"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&obj->pitch, &obj->dPitch);
        obj->state++;
        break;
    case 1:
        if (obj->roll > 0xB4000)
            goto rotate; /* FAKE(goto): share the angle update. */
        obj->state++;
        /* fall through */
    case 2:
        if (obj->roll <= 0xB5000)
            goto rotate; /* FAKE(goto): share the angle update. */
        obj->pitch = 0;
        obj->roll = 0;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->dRoll = 0;
        obj->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    rotate:
        updateFlightAngles(&obj->pitch, &obj->dPitch);
        return 0;
    default:
        obj->state = 0;
    }
    return 0;
}
