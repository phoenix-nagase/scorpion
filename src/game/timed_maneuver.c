#include "escort.h"

extern int gTrailFrame, gAimWarningLimit;
int findClosestOpponent(Escort *, int *);
int horizontalDistance(int *, int *);
void createFlash(int *);
int aimAtObject(Escort *, Escort *);

int biosRand(void);

int doTimedManeuver(Escort *obj) {
    int pos[4], target;
    static void *const states[] = {
        &&wait, &&trail, &&begin, &&climb, &&slow, &&finish
    };
    /* FAKE(asm): preserve the original register allocation */
    register int divisor __asm__("$3");
    register int value __asm__("$2");
    register int scale __asm__("$17");
    register int range __asm__("$16");

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj->mode = 0;
    obj->pad54[1] = 0;
    __asm__ volatile("" : : : "$5", "memory"); /* FAKE(asm): reload object fields */
    findClosestOpponent(obj, &target);
    if (target < 0)
        return 0;
    value = 5;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)obj->stateB > (unsigned)value)
        goto done; /* FAKE(goto): share the state update. */
    value = obj->stateB << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
wait:
    if (horizontalDistance(&obj->x, &gFlightObjects[target]->x) > 0x4000)
        return 0;
    obj->pad120[5] = 30;
    obj->stateB++;
trail:
    value = gTrailFrame;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    divisor = 3;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): preserve load and argument order */
    if (!(divisor = value % divisor)) {
        pos[0] = obj->x;
        pos[1] = obj->y;
        value = obj->z;
        __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        pos[2] = value;
        value = biosRand();
        scale = 546;
        __asm__("" : "=r"(scale) : "0"(scale)); /* FAKE(asm): preserve load and argument order */
        value /= scale;
        range = 60;
        __asm__("" : "=r"(range) : "0"(range)); /* FAKE(asm): preserve load and argument order */
        divisor = value % range;
        pos[0] += (divisor - 30) << 12;
        pos[1] += 0x1E000;
        value = biosRand() / scale;
        divisor = value % range;
        pos[2] += (divisor - 30) << 12;
        createFlash(pos);
    }
    if (--obj->pad120[5])
        goto done; /* FAKE(goto): share the state update. */
    goto advance; /* FAKE(goto): share the state update. */
begin:
    divisor = obj->pad148[4];
    value = gAimWarningLimit;
    divisor *= value;
    __asm__ volatile("nop" : "=r"(divisor) : "0"(divisor) : "memory"); /* FAKE(asm): retain padding after mflo */
    obj->pad148[4] = obj->y - divisor;
    obj->pad120[5] = 0xA000;
    obj->stateB++;
climb:
    obj->y -= obj->pad120[5];
    if (obj->pad120[5] < 0x30000)
        obj->pad120[5] += 512;
    if (obj->y < gFlightObjects[target]->y || obj->y < obj->pad148[4])
        goto advance; /* FAKE(goto): share the state update. */
    goto done; /* FAKE(goto): share the state update. */
slow:
    obj->y -= obj->pad120[5];
    obj->pad120[5] -= 1024;
    if (obj->pad120[5] > 0)
        goto done; /* FAKE(goto): share the state update. */
advance:
    obj->stateB++;
    goto done; /* FAKE(goto): share the state update. */
finish:
    obj->stateA = 1;
    obj->stateE = 0;
    obj->stateD = 0;
    obj->stateC = 0;
    obj->stateB = 0;
done:
    if (obj->stateB >= 2)
        aimAtObject(obj, gFlightObjects[target]);
    return 0;
}
