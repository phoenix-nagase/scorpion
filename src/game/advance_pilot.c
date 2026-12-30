#include "types.h"

typedef struct {
    int pad00[9], model, pad28[12], speed, pad5C[57], mode, target;
} SpeedPilot;

extern SpeedPilot *gFlightObjects[];
extern int gSpeedLimits[][9], gPilotLowSpeeds[][9], gPilotTopSpeeds[][9];
extern int gMissionError;
void approachFlightSpeed(SpeedPilot *, int);

void advancePilot(SpeedPilot *arg) {
    /* FAKE(asm): preserve the original register allocation */
    register SpeedPilot *obj __asm__("$5");
    /* FAKE(asm): keep the common speed expression in v0. */
    register int speed __asm__("$2");
    int mode;

    static void *const states[] = {
        &&done, &&normal, &&minimum, &&maximum, &&boost,
        &&bad, &&bad, &&bad, &&bad, &&bad,
        &&scale10, &&scale11, &&scale12, &&scale13, &&equal,
        &&scale15, &&scale16, &&scale17, &&scale18, &&scale19,
        &&scale20, &&scale21, &&scale22
    };
    /* FAKE(asm): preserve mode dispatch range check. */
    register int index __asm__("$2");
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    obj = arg;
    mode = obj->mode;
    __asm__("" : "=r"(mode) : "0"(mode)); /* FAKE(asm): preserve load and argument order */
    index = 22;
    __asm__("" : "=r"(index) : "0"(index)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)mode > (unsigned)index)
        goto bad; /* FAKE(goto): preserve common speed dispatch tails. */
    index = mode << 2;
    goto **(void **)((char *)states + index); /* FAKE(goto): reproduce the indexed state dispatch */
normal:
    approachFlightSpeed(obj, gSpeedLimits[obj->model][0]);
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    goto done; /* FAKE(goto): preserve common speed dispatch tails. */
minimum:
    approachFlightSpeed(obj, gPilotLowSpeeds[obj->model][0]);
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    goto done; /* FAKE(goto): preserve common speed dispatch tails. */
maximum:
    approachFlightSpeed(obj, gPilotTopSpeeds[obj->model][0]);
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    goto done; /* FAKE(goto): preserve common speed dispatch tails. */
boost:
    speed = gPilotTopSpeeds[obj->model][0] * 269;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale10:
    speed = gFlightObjects[obj->target]->speed * 11;
    __asm__("" : "=r"(speed) : "0"(speed)); /* FAKE(asm): preserve load and argument order */
    speed *= 14;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale11:
    speed = gFlightObjects[obj->target]->speed * 179;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale12:
    speed = gFlightObjects[obj->target]->speed * 41;
    __asm__("" : "=r"(speed) : "0"(speed)); /* FAKE(asm): preserve load and argument order */
    speed = speed + (speed << 2);
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale13:
    speed = gFlightObjects[obj->target]->speed * 23;
    __asm__("" : "=r"(speed) : "0"(speed)); /* FAKE(asm): preserve load and argument order */
    speed = speed + (speed << 2);
    speed <<= 1;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
equal:
    approachFlightSpeed(obj, gFlightObjects[obj->target]->speed);
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    goto done; /* FAKE(goto): preserve common speed dispatch tails. */
scale15:
    speed = gFlightObjects[obj->target]->speed * 47;
    __asm__("" : "=r"(speed) : "0"(speed)); /* FAKE(asm): preserve load and argument order */
    {
        int multiple = (speed << 2) - speed;
        __asm__("" : "=r"(multiple) : "0"(multiple)); /* FAKE(asm): preserve load and argument order */
        speed = multiple << 1;
    }
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale16:
    speed = gFlightObjects[obj->target]->speed * 11;
    __asm__("" : "=r"(speed) : "0"(speed)); /* FAKE(asm): preserve load and argument order */
    {
        /* FAKE(asm): leave the intermediate multiple in v1. */
        register int multiple __asm__("$3") = speed * 28;
        __asm__("" : "=r"(multiple) : "0"(multiple)); /* FAKE(asm): preserve load and argument order */
        speed = multiple - gFlightObjects[obj->target]->speed;
    }
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale17:
    speed = gFlightObjects[obj->target]->speed * 333;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale18:
    speed = gFlightObjects[obj->target]->speed * 358;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale19:
    speed = gFlightObjects[obj->target]->speed * 384;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale20:
    speed = gFlightObjects[obj->target]->speed * 512;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale21:
    speed = gFlightObjects[obj->target]->speed * 768;
    goto apply; /* FAKE(goto): preserve common speed dispatch tails. */
scale22:
    speed = gFlightObjects[obj->target]->speed * 1024;
apply:
    approachFlightSpeed(obj, speed / 4096 << 4);
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    goto done; /* FAKE(goto): preserve common speed dispatch tails. */
bad:
    gMissionError = 257;
done:
    return;
}
