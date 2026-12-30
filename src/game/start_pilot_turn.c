#include "banking.h"

int bankRight(BankingPilot *, int);
int bankLeft(BankingPilot *, int);

int startPilotTurn(BankingPilot *obj, int angle, int limit) {
    switch (obj->bank) {
    case 0:
        obj->progress = 0;
        obj->dYaw = 0;
        obj->dPitch = 0;
        obj->dr = 0;
        obj->dp = 0;
        if (angle >= 0) {
            obj->target = angle << 12;
            obj->dRoll = gPilotRollRates[obj->model][0];
            obj->roll = 0;
            obj->step = bankRight;
        } else {
            obj->target = angle << 12;
            obj->dRoll = -gPilotRollRates[obj->model][0];
            obj->roll = 0x168000;
            obj->step = bankLeft;
        }
        obj->bank++;
        /* fall through */
    case 1:
        if (!obj->step(obj, limit))
            return 0;
        obj->bank = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    default:
        obj->bank = 0;
    }
    return 0;
}
