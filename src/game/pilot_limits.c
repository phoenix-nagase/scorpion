#include "types.h"

extern int gPilotLimitDefaults[];
extern int gPilotTopSpeeds[], gSpeedLimits[], gPilotLowSpeeds[];
extern int gPilotPitchLimits[], gPilotPitchRates[], gPilotTurnRates[], gPilotRollRates[];

#define RATE(n) (*(int *)((char *)gPilotLimitDefaults + temp + (n)))
#define LIMIT(dst) (*(int *)((char *)(dst) + offset))

void initPilotLimits(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int offset __asm__("$4");
    register int i __asm__("$5");

    i = 0;
    do {
        offset = i << 3;
        __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        temp = i * 28;
        value = RATE(0);
        offset = (offset + i) << 2;
        LIMIT(gPilotTopSpeeds) = value;
        LIMIT(gSpeedLimits) = RATE(4);
        LIMIT(gPilotLowSpeeds) = RATE(8);
        LIMIT(gPilotPitchLimits) = RATE(12);
        LIMIT(gPilotPitchRates) = RATE(16);
        LIMIT(gPilotTurnRates) = RATE(20);
        value = RATE(24);
        i++;
        LIMIT(gPilotRollRates) = value;
    } while (i < 24);
}
