#include "escort.h"

extern int gTrailFrame, gAimWarningLimit;
int findClosestOpponent(Escort *, int *);
int horizontalDistance(int *, int *);
void createFlash(int *);
int aimAtObject(Escort *, Escort *);

int doManeuverThree(Escort *obj) {
    int pos[4], target;
    int result;
    /* FAKE(asm): preserve the original register allocation */
    register int divisor __asm__("$3");
    register int value __asm__("$2");

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->mode = 0;
    obj->pad54[1] = 0;
    __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
    findClosestOpponent(obj, &target);
    result = 0;
    if (target < 0)
        return 0;
    switch (obj->stateB) {
    case 0:
        if (horizontalDistance(&obj->x, &gFlightObjects[target]->x) > 0x4000)
            return 0;
        obj->pad120[5] = 30;
        obj->stateB++;
        /* fall through */
    case 1:
        if (obj->pad120[5] > 0) {
            value = gTrailFrame;
            divisor = 3;
            __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
            if (!(divisor = value % divisor)) {
                pos[0] = obj->x;
                pos[1] = obj->y;
                pos[2] = obj->z;
                pos[1] += 0x1E000;
                createFlash(pos);
            }
            obj->pad120[5]--;
            break;
        }
        value = gAimWarningLimit * 5;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        divisor = (value << 3) - value;
        obj->pad148[4] = obj->y - (divisor << 3);
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        obj->pad120[5] = 0xA000;
        obj->stateB++;
        /* fall through */
    case 2:
        obj->y -= obj->pad120[5];
        if (obj->pad120[5] < 0x30000)
            obj->pad120[5] += 512;
        value = gTrailFrame;
        divisor = 3;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        if (!(divisor = value % divisor)) {
            pos[0] = obj->x;
            pos[1] = obj->y;
            pos[2] = obj->z;
            pos[1] += 0x1E000;
            createFlash(pos);
        }
        if (obj->y < gFlightObjects[target]->y || obj->y < obj->pad148[4])
            obj->stateB++;
        break;
    case 3:
        obj->y -= obj->pad120[5];
        value = gTrailFrame;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        divisor = 3;
        __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
        if (!(divisor = value % divisor)) {
            pos[0] = obj->x;
            pos[1] = obj->y;
            pos[2] = obj->z;
            pos[1] += 0x1E000;
            createFlash(pos);
        }
        obj->pad120[5] -= 1024;
        if (obj->pad120[5] <= 0) {
            obj->stateB = 0;
            result = 2;
        }
        break;
    }
    if (obj->stateB >= 2)
        aimAtObject(obj, gFlightObjects[target]);
    return result;
}
