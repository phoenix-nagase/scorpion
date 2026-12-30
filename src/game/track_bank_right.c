#include "banking.h"

void getAimAngles(int *, int *, int *);

int trackBankRight(BankingPilot *obj, BankingPilot *target, int angle) {
    int rate = gPilotRollRates[obj->model][0];
    int angles[2], value;
    if (obj->roll < angle - rate)
        obj->dRoll = rate;
    else if (obj->roll > angle + rate)
        obj->dRoll = -rate;
    else
        obj->dRoll = 0;
    value = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0] *
            (obj->roll / 4096);
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    obj->dy = value;
    obj->dy = obj->dy / 64 * 64;
    __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
    updateFlightAngles(&obj->savedPitch, &obj->dp);
    updateFlightAngles(&obj->pitch, &obj->dPitch);
    {
        int yaw = obj->yaw;
        int dy = obj->dy;
        __asm__("" : "=r"(yaw) : "0"(yaw), "r"(dy), "r"(&obj->x) : "$5"); /* FAKE(asm): preserve load and argument order */
        obj->yaw = yaw + dy;
    }
    getAimAngles(&obj->x, &target->x, angles);
    if (abs(angles[1]) < 12) {
        obj->dy = 0;
        return 1;
    }
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    return 0;
}
