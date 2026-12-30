#include "pilot.h"

extern int gPilotRollRates[][9], gPilotPitchRates[][9];
void updateFlightAngles(int *, int *);
extern int gPilotPitchLimits[][9];

int followAltitude(Pilot *obj, Pilot *arg) {
    register Pilot *other __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int index __asm__("$2") = obj->model; /* FAKE(asm): preserve register allocation */
    register int raw __asm__("$2") = gPilotPitchRates[index][0]; /* FAKE(asm): preserve register allocation */
    register int turn __asm__("$3"); /* FAKE(asm): preserve register allocation */
    int rate;
    int limit;

    __asm__("" : "=r"(raw) : "0"(raw) : "memory"); /* FAKE(asm): reload object fields */
    turn = obj->turn;
    __asm__("" : "=r"(arg) : "0"(arg), "r"(turn)); /* FAKE(asm): preserve load and argument order */
    other = arg;
    rate = raw * 2;
    switch (turn) {
    case 0:
        if (obj->y - other->y >= 0)
            obj->dPitch = rate;
        else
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
        if (obj->pitch < 0xB4000) {
            if (obj->y > -81920000) {
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                if (obj->y - other->y > 0)
                    return 0;
                obj->dPitch = 0;
                goto done; /* FAKE(goto): retain shared dispatch tails. */
            }
        } else {
            register int floor __asm__("$3") = -8192000; /* FAKE(asm): preserve register allocation */
            if (obj->y < floor) {
                __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
                if (obj->y - other->y < 0)
                    return 0;
            }
        }
        obj->dPitch = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
done:
        return 1;
    default:
        obj->turn = 0;
    }
    return 0;
}
