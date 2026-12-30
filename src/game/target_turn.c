#include "banking.h"

void getAimAngles(int *, int *, int *);
int trackBankRight(BankingPilot *, BankingPilot *, int);
int trackBankLeft(BankingPilot *, BankingPilot *, int);
int biosRand(void);
typedef int (*TargetBankAction)(BankingPilot *, BankingPilot *, int);

int beginTargetTurn(BankingPilot *obj, BankingPilot *target, int rate) {
    int angles[2], value, divisor;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    getAimAngles(&obj->x, &target->x, angles);
    switch (obj->bank) {
    case 0:
        if (abs(angles[1]) > 1024) {
            value = biosRand();
            divisor = 327;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            value /= divisor;
            divisor = 100;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            if (value % divisor < 30) {
                if (angles[1] < 0)
                    angles[1] += 4096;
                else
                    angles[1] -= 4096;
            }
        }
        obj->progress = 300;
        obj->dYaw = 0;
        obj->dPitch = 0;
        obj->dr = 0;
        obj->dp = 0;
        if (angles[1] >= 0) {
            int rate = gPilotRollRates[obj->model][0];
            obj->roll = 0;
            obj->dRoll = rate;
            obj->step = (BankAction)trackBankRight;
        } else {
            obj->dRoll = -gPilotRollRates[obj->model][0];
            obj->roll = 0x168000;
            obj->step = (BankAction)trackBankLeft;
        }
        obj->bank++;
        /* fall through */
    case 1:
        if (abs(angles[1]) >= 1024)
            rate = gPilotTurnRates[obj->model][0] * 4100;
        else if (abs(angles[1]) < 135)
            rate = gPilotTurnRates[obj->model][0] * 615;
        else {
            rate = gPilotTurnRates[obj->model][0] * 41;
            __asm__("" : "=r"(rate) : "0"(rate)); /* FAKE(asm): preserve load and argument order */
            {
                /* FAKE(asm): preserve the original register allocation */
                register int angle __asm__("$3") = angles[1];
                int factor;
                __asm__("" : "=r"(angle) : "0"(angle)); /* FAKE(asm): preserve load and argument order */
                factor = 127;
                __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
                rate *= (abs(angle) - 148) / factor * 10 + 40;
            }
        }
        if (((TargetBankAction)obj->step)(obj, target, rate)) {
            obj->dRoll = 0;
            obj->dYaw = 0;
            obj->dPitch = 0;
            obj->dr = 0;
            obj->dy = 0;
            obj->dp = 0;
        } else if (obj->progress-- > 0)
            break;
        obj->bank = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    default:
        obj->bank = 0;
    }
    return 0;
}
