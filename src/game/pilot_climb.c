#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);

int climbPilot(Pilot *obj) {
    int roll = gPilotRollRates[obj->model][0];
    int pitch = gPilotPitchRates[obj->model][0];
    switch (obj->turn) {
    case 0:
        obj->dPitch = pitch * 2;
        obj->turn++;
        /* fall through */
    case 1:
        if ((unsigned)(obj->pitch - 0xB3000) > 0x2000) {
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
            break;
        }
        obj->pitch = 0xB4000;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->dPitch = 0;
        obj->turn++;
        break;
    case 2:
        obj->dRoll = roll;
        obj->turn++;
        /* fall through */
    case 3:
        if ((unsigned)(obj->roll - 0xB3000) > 0x2000) {
            updateFlightAngles(&obj->pitch, &obj->dPitch);
            obj->savedPitch = obj->pitch;
            obj->savedYaw = obj->yaw;
            obj->savedRoll = obj->roll;
            break;
        }
        {
            /* FAKE(asm): preserve the original register allocation */
            register int half __asm__("$3") = 0xB0000;
            int yaw = obj->yaw;
            obj->pitch = 0;
            __asm__ volatile("" : "=r"(half) : "0"(half), "r"(yaw) : "memory"); /* FAKE(asm): reload object fields */
            obj->yaw = yaw + (half | 0x4000);
        }
        obj->roll = 0;
        obj->savedPitch = obj->pitch;
        obj->savedYaw = obj->yaw;
        obj->savedRoll = obj->roll;
        obj->dRoll = 0;
        obj->turn = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    default:
        obj->turn = 0;
    }
    return 0;
}
