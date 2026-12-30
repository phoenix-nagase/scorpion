#include "banking.h"

int bankLeft(BankingPilot *obj, int limit) {
    int roll = obj->roll;
    __asm__ volatile("" : : "r"(roll) : "memory"); /* FAKE(asm): reload object fields */
    if (roll > 0x168000 - limit) {
        int value = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0] *
                  (roll / 4096 - 360);
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        obj->dy = value;
        obj->dy = obj->dy / 64 * 64;
    } else {
        obj->dRoll = 0;
    }
    updateFlightAngles(&obj->savedPitch, &obj->dp);
    updateFlightAngles(&obj->pitch, &obj->dPitch);
    obj->yaw += obj->dy;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->progress += obj->dy;
    if (obj->progress <= obj->target) {
        obj->dy = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    }
    return 0;
}
