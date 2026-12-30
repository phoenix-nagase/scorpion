#include "types.h"

extern int gFlightScale, gAltitudeStep, gAimWarningLimit, gCampaignStage, gFlightTurnScale;
extern int gFlightRule, gFlightSpeedScale, gSpeedStep, gDifficulty, gControllerLayout;
extern int gAltitudeSpeedLimits[], gSmallObjects[];
extern s16 gAccelerationRates[], gCoastRates[], gBrakeRates[], gPitchSpeedDelta[];
extern s16 gBaseAcceleration[], gBaseCoast[], gBaseBrake[], gBaseAltitudeLimits[], gBasePitchDeltas[];
extern u16 gStageFlightLimits[];
extern s16 gFlightBank;
extern u8 gFlightModelStats[];
extern int findFreeSmallObject(void);
extern int playProgramVoice(int, int, int, int); /* PROTO: final arguments occupy outgoing stack slots */
extern void computeVelocity(int *);

#define F(off) p[(off) / 4]
#define STAT(idx, off) (*(int *)((int)gFlightModelStats + (idx) + (off)))
#define MODEL_INDEX() do { \
    value = (temp << 3) - temp; \
    value <<= 2; \
} while (0)

void initFlightDynamics(void *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int note __asm__("$16");
    register int *p __asm__("$17");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    register int t0 __asm__("$8");
    register int t1 __asm__("$9");
    register int t2 __asm__("$10");
    register int t3 __asm__("$11");
    volatile int args[6]; /* FAKE(volatile): preserve outgoing argument stores at sp + 16 */

    value = gFlightScale;
    temp = 1250;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value <<= 12;
    c = value / temp;
    p = object;
    if (c < 0) c += 15;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    temp = gFlightScale;
    c >>= 4;
    gAltitudeStep = c << 12;
    a = 1000;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = temp << 12;
    value /= a;
    temp <<= 16;
    gAimWarningLimit = value;
    value = 6750;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    value = gCampaignStage;
    F(0x15c) = 0;
    F(0x154) = 0;
    F(0x14c) = 0;
    F(0x20) = 0;
    F(0x12c) = 0;
    F(0x110) = 0;
    F(0x1a0) = 0;
    F(0x19c) = 0;
    F(0x10c) = 0;
    value <<= 1;
    gFlightTurnScale = temp;
    temp = 1;
    F(48) = temp;
    value = *(u16 *)((int)gStageFlightLimits + value);
    F(40) = temp;
    F(0x118) = value;
    value = (c << 3) - c;
    value = (value << 3) - c;
    F(0x134) = value << 11;
    value = (c << 1) + c;
    temp = value << 13;
    F(0x124) = 65;
    F(0x128) = 9999;
    value = gFlightRule;
    gFlightSpeedScale = c;
    b = c << 11;
    gSpeedStep = b;
    F(0x13c) = b;
    F(0x138) = temp;
    F(0x130) = temp;
    if (value) {
        value = (temp >> 1) + temp;
        F(0x130) = value;
        F(0x138) = value;
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = F(0x130);
    if (value < 0) value += 255;
    F(88) = value >> 8;
    value = F(36);
    temp = (value << 3) - value;
    temp <<= 2;
    temp = *(s16 *)((int)gFlightModelStats + temp);
    value = gDifficulty;
    F(68) = temp;
    if (!value) {
        value = (temp << 1) + temp;
        F(68) = value;
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = gDifficulty;
        if (temp == 1) F(68) <<= 1;
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    F(284) = F(68);
    if (gControllerLayout) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        MODEL_INDEX();
        value = STAT(value, 8);
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(372) = value;
        MODEL_INDEX();
        value = gFlightModelStats[value + 12];
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(376) = value;
        value -= 20;
        F(380) = value;
        MODEL_INDEX();
        value = STAT(value, 16);
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(360) = value;
        MODEL_INDEX();
        value = STAT(value, 20);
        F(368) = value;
        F(364) = value + 360;
        F(384) = 960;
        F(388) = 64;
        F(392) = 32;
    } else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        MODEL_INDEX();
        value = STAT(value, 8);
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(372) = value;
        F(396) = value;
        MODEL_INDEX();
        value = gFlightModelStats[value + 12];
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(376) = value;
        F(400) = value;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = F(376);
        a = F(372);
        value -= 20;
        F(380) = value;
        F(404) = value;
        MODEL_INDEX();
        value = STAT(value, 16);
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        temp = F(36);
        F(360) = value;
        MODEL_INDEX();
        value = STAT(value, 20);
        F(368) = value;
        F(364) = value + 360;
        value = (a << 1) + a;
        value = (value << 2) - a;
        temp = (value << 3) - value;
        temp = (temp << 2) - a;
        if (temp < 0) temp += 255;
        value = F(376);
        temp >>= 8;
        F(384) = temp;
        temp = (value << 1) + value;
        temp = (temp << 4) - value;
        value = (temp << 2) - temp;
        value <<= 1;
        if (value < 0) value += 255;
        F(388) = value >> 8;
        value = F(380);
        temp = (value << 1) + value;
        temp = (temp << 3) - value;
        value = temp << 2;
        temp += value;
        temp <<= 1;
        if (temp < 0) temp += 255;
        F(392) = temp >> 8;
    }
    b = 0;
    t3 = (int)gAccelerationRates;
    t0 = 65535;
    d = gFlightSpeedScale;
    t2 = (int)gCoastRates;
    t1 = (int)gBrakeRates;
    do {
        value = b << 1;
        a = *(s16 *)((int)gBaseAcceleration + value);
        temp = F(36);
        c = value + t3;
        MODEL_INDEX();
        value = STAT(value, 4);
        a *= value;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        if (a < 0) a += t0;
        a >>= 16;
        a *= d;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        __asm__("" : : "r"(a) : "$2"); /* FAKE(asm): preserve load and argument order */
        value = b << 1;
        if (a < 0) a += 2047;
        *(s16 *)c = a >> 11;
        a = *(s16 *)((int)gBaseCoast + value);
        temp = F(36);
        c = value + t2;
        MODEL_INDEX();
        value = STAT(value, 4);
        a *= value;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        if (a < 0) a += t0;
        a >>= 16;
        a *= d;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        __asm__("" : : "r"(a) : "$2"); /* FAKE(asm): preserve load and argument order */
        value = b << 1;
        if (a < 0) a += 2047;
        *(s16 *)c = a >> 11;
        __asm__("" : : "r"(value)); /* FAKE(asm): preserve load and argument order */
        temp = value + t1;
        value = *(s16 *)((int)gBaseBrake + value);
        value *= d;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        b++;
        if (value < 0) value += 2047;
        *(s16 *)temp = value >> 11;
    } while (b < 64);
    b = 0;
    t1 = (int)gAltitudeSpeedLimits;
    t0 = (int)gBaseAltitudeLimits;
    d = gFlightSpeedScale;
    do {
        value = b << 2;
        c = value + t1;
        value = b << 1;
        value += t0;
        temp = F(36);
        a = *(s16 *)value;
        MODEL_INDEX();
        value = STAT(value, 24);
        a <<= 16;
        a /= value;
        a *= d;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        b++;
        if (a < 0) a += 255;
        *(int *)c = a >> 8;
    } while (b < 24);
    b = 0;
    d = (int)gPitchSpeedDelta;
    c = (int)gBasePitchDeltas;
    a = gFlightSpeedScale;
    do {
        value = b << 1;
        temp = value + d;
        value += c;
        value = *(s16 *)value;
        value *= a;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        b++;
        if (value < 0) value += 255;
        *(s16 *)temp = value >> 8;
    } while (b < 16);
    note = 106;
    args[0] = note;
    args[1] = 96;
    args[2] = 96;
    b = 0;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    a = gFlightBank;
    *(s16 *)(p + 106) = playProgramVoice(a, b, 0, 36);
    args[0] = note;
    args[1] = 64;
    args[2] = 64;
    b = 0;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    a = gFlightBank;
    *(s16 *)((int)p + 426) = playProgramVoice(a, b, 2, 40);
    F(140) = F(92);
    F(144) = F(96);
    value = F(100);
    a = (int)(p + 18);
    __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
    F(148) = value;
    computeVelocity((int *)a);
    b = findFreeSmallObject();
    value = (b << 3) + b;
    value = (value << 2) + b;
    value <<= 3;
    temp = 2;
    *(int *)((int)gSmallObjects + value + 48) = temp;
    *(int *)((int)gSmallObjects + value + 288) = 0;
}
