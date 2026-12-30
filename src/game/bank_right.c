#include "banking.h"

int bankRight(BankingPilot *obj, int limit) {
    /* FAKE(asm): preserve the original register allocation */
    register int current __asm__("$4") = obj->roll;
    if (current < limit) {
        register int roll __asm__("$5") = current; /* FAKE(asm): keep the shifted angle in a1. */
        register int value __asm__("$2"); /* FAKE(asm): hold the product in v0. */
        int rate = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0];
        if (roll < 0)
            roll += 4095;
        roll >>= 12;
        value = rate * roll;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        obj->dy = value;
        obj->dy = obj->dy / 64 * 64;
    } else {
        obj->dRoll = 0;
    }
    updateFlightAngles(&obj->savedPitch, &obj->dp);
    updateFlightAngles(&obj->pitch, &obj->dPitch);
    obj->yaw += obj->dy;
    obj->progress += obj->dy;
    if (obj->progress >= obj->target) {
        obj->dy = 0;

        return 1;
    }
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    return 0;
}
