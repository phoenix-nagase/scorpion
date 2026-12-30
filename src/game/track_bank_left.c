#include "banking.h"

void getAimAngles(int *, int *, int *);

int trackBankLeft(BankingPilot *obj, BankingPilot *arg, int angle) {
    register BankingPilot *target __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int rate __asm__("$4") = gPilotRollRates[obj->model][0]; /* FAKE(asm): preserve register allocation */
    int angles[2];
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int boundary __asm__("$3"); /* FAKE(asm): preserve register allocation */
    __asm__("" : "=r"(rate) : "0"(rate)); /* FAKE(asm): preserve load and argument order */
    boundary = 0x168000;
    value = obj->roll;
    __asm__("" : "=r"(arg) : "0"(arg), "r"(value)); /* FAKE(asm): preserve load and argument order */
    target = arg;
    if (value >= rate + boundary - angle) {
        value = -rate;
        obj->dRoll = value;
    } else {
        register int threshold __asm__("$2") = 0x168000; /* FAKE(asm): preserve register allocation */
        register int roll __asm__("$3") = obj->roll; /* FAKE(asm): preserve register allocation */
        __asm__("" : "=r"(threshold) : "0"(threshold), "r"(roll)); /* FAKE(asm): preserve load and argument order */
        if (roll <= (threshold - rate) - angle)
            obj->dRoll = rate;
        else
            obj->dRoll = 0;
    }
    value = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0] *
            (obj->roll / 4096 - 360);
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
