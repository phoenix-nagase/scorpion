#include "banking.h"

void getAimAngles(int *, int *, int *);
int bankTowardTarget(BankingPilot *, BankingPilot *);

int pointPilotAtTarget(BankingPilot *obj, BankingPilot *arg) {
    register BankingPilot *target __asm__("$18"); /* FAKE(asm): preserve register allocation */
    int angles[2];
    register int result __asm__("$17"); /* FAKE(asm): preserve register allocation */
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    {
        register int state __asm__("$3") = obj->state; /* FAKE(asm): preserve register allocation */
        __asm__("" : "=r"(arg) : "0"(arg), "r"(state)); /* FAKE(asm): preserve load and argument order */
        target = arg;
        result = 0;

        switch (state) {
        case 0:
            getAimAngles(&obj->x, &target->x, angles);
            if (abs(angles[1]) < 12) {
                result = 6;
                break;
            }
            obj->state++;
            /* fall through */
        case 1:
            if (bankTowardTarget(obj, target)) {
                obj->savedPitch = obj->pitch;
                obj->savedYaw = obj->yaw;
                obj->savedRoll = obj->roll;
                obj->state = 0;
                result = 6;
            }
            break;
        default:
            obj->state = 0;
        }
    }
    return result;
}
