#include "banking.h"

int finishPilotTurn(BankingPilot *obj) {
    switch (obj->bank) {
    case 0:
        if (obj->roll < 0xB4000)
            obj->dRoll = -gPilotRollRates[obj->model][0];
        else
            obj->dRoll = gPilotRollRates[obj->model][0];
        obj->progress = abs(obj->roll);
        if (obj->progress > 0xB4000)
            obj->progress = 0x168000 - obj->progress;
        obj->bank++;
        /* fall through */
    case 1:
        if (obj->progress <= 0) {
            obj->dy = 0;
            obj->dRoll = 0;
            obj->roll = 0;
            obj->bank = 0;
            return 1;
        }
        obj->roll += obj->dRoll;
        if (obj->roll < 0xB4000) {
            int rate = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0];
            /* FAKE(asm): preserve the original register allocation */
            register int roll __asm__("$3") = obj->roll;
            register int value __asm__("$2");
            if (roll < 0)
                roll += 4095;
            roll >>= 12;
            value = rate * roll;
            __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            obj->dy = value;
        } else {
            int value = gPilotPitchRates[obj->model][0] / gPilotTurnRates[obj->model][0] *
                        (obj->roll / 4096 - 360);
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            obj->dy = value;
        }
        __asm__ volatile("" : : : "$4", "memory"); /* FAKE(asm): reload object fields */
        updateFlightAngles(&obj->savedPitch, &obj->dp);
        obj->yaw += obj->dy;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        obj->progress -= abs(obj->dRoll);
        break;
    default:
        obj->bank = 0;
    }
    return 0;
}
