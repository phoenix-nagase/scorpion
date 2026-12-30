#include "pilot.h"

typedef struct {
    int weight, type, action, arg1, arg2;
} PilotChoice;

extern int gPilotActions[], gMissionError;
int biosRand(void);
int findClosestOpponent(Pilot *, int *);

int choosePilotAction(Pilot *obj, PilotChoice *entry) {
    int target;
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int factor __asm__("$3");
    register int divisor __asm__("$4");
    register int total __asm__("$18");
    register int fallback __asm__("$19");
    register int roll __asm__("$20");
    value = biosRand();
    factor = 327;
    __asm__("" : "=r"(factor) : "0"(factor)); /* FAKE(asm): preserve load and argument order */
    value /= factor;
    divisor = 100;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
    factor = value % divisor;
    total = 0;
    fallback = 3;
    roll = factor % divisor;
    for (;;) {
        total += entry->weight;
        if (roll < total) {
            if (entry->type < 10) {
                obj->type = entry->type;
            } else if (entry->type < 30) {
                obj->type = entry->type;
                obj->opponent = 0;
            } else if (entry->type < 50) {
                if (obj->target < 0)
                    obj->type = fallback;
                else {
                    obj->type = entry->type - 20;
                    obj->opponent = obj->target;
                }
            } else if (entry->type < 70) {
                findClosestOpponent(obj, &target);
                if (target < 0)
                    obj->type = fallback;
                else {
                    obj->type = entry->type - 40;
                    obj->opponent = obj->target;
                }
            }
            if (entry->action > 10) {
                obj->action = gPilotActions[0];
                gMissionError = 256;
            } else {
                obj->action = gPilotActions[entry->action];
            }
            obj->arg1 = entry->arg1;
            obj->arg2 = entry->arg2;
            break;
        }
        entry++;
    }
    return roll;
}
