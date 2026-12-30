#include "banking.h"

int beginTargetTurn(BankingPilot *, BankingPilot *, int);
int finishPilotTurn(BankingPilot *);

int bankTowardTarget(BankingPilot *obj, BankingPilot *target) {
    int rate = gPilotTurnRates[obj->model][0] * 4100;
    switch (obj->turn) {
    case 0:
        if (!beginTargetTurn(obj, target, rate))
            return 0;
        obj->turn++;
        break;
    case 1:
        if (!finishPilotTurn(obj))
            return 0;
        obj->turn = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 2;
    default:
        obj->turn = 0;
    }
    return 0;
}
