#include "pilot.h"
extern int gPilotTurnRates[][9];
int startPilotTurn(Pilot *, int, int);
int finishPilotTurn(Pilot *);

int turnManeuver(Pilot *obj, int angle, int speed) {
    int rate = gPilotTurnRates[obj->model][0] * 41;
    __asm__("" : "=r"(rate) : "0"(rate)); /* FAKE(asm): preserve load and argument order */
    rate *= speed;
    __asm__("nop" : "=r"(rate) : "0"(rate)); /* FAKE(asm): retain padding after mflo */
    switch (obj->turn) {
    case 0:
        if (!startPilotTurn(obj, angle, rate))
            return 0;
        obj->turn++;
        break;
    case 1:
        if (!finishPilotTurn(obj))
            return 0;
        obj->turn = 0;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        return 1;
    default:
        obj->turn = 0;
    }
    return 0;
}
