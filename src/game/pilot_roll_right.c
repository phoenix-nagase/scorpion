#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);

int pilotRollRight(Pilot *obj) {
    int rate = gPilotRollRates[obj->model][0];
    obj->y += 0x400;
    switch (obj->state) {
    case 0:
        obj->dRoll = (rate * 6144 / 4096);
        obj->state++;
        /* fall through */
    case 1:
        if ((unsigned)(obj->roll - 0xB3000) > 0x2000)
            goto rotate; /* FAKE(goto): share the angle update. */
        obj->state++;
        /* fall through */
    case 2:
        if (obj->roll > 0xB3000) {
        rotate:
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
            break;
        }
        obj->pitch = 0;
        obj->roll = 0;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->dRoll = 0;
        obj->state = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    default:
        obj->turn = 0;
    }
    return 0;
}
