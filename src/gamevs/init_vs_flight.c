#include "types.h"

typedef struct { int words[16][7]; } VsFlightStats;
typedef struct { s16 samples[64]; } VsResponse;
typedef struct { s16 samples[24]; } VsSpeedLimits;
typedef struct { s16 samples[16]; } VsSpeedDeltas;
typedef struct {
    VsFlightStats stats;
    VsResponse yaw, pitch, roll;
    VsSpeedLimits limits;
    VsSpeedDeltas deltas;
} VsPerformance;
extern VsFlightStats gVsFlightStats;
extern VsResponse gVsYawResponse, gVsPitchResponse, gVsRollResponse;
extern VsSpeedLimits gVsSpeedLimits;
extern VsSpeedDeltas gVsSpeedDeltas;
extern u8 gPlayerFlights[], gSmallObjectActive[], gSmallObjectTimer[];
extern int gFlightScale, gSpeedStep, gAltitudeStep, gAimWarningLimit, gStartSpeed, gVsFlightRatio;
extern s16 gFlightSoundBank;
int playProgramVoice(int, int, int, int, ...);
void computeVelocity(void *);
int findFreeSmallObject(void);

#define FLIGHT(field) (*(int *)(flight + (field)))

void initVersusFlight(int side) {
    /* FAKE(pad): explicit stack arguments preserve the voice parameter ordering. */
    volatile int params[3]; /* FAKE(expr): force field reload. */
    VsPerformance perf;
    register int right __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int pitch __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int flight __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int p __asm__("$19") = side; /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int speed __asm__("$8"); /* FAKE(asm): preserve register allocation */
    register int bias __asm__("$9"); /* FAKE(asm): preserve register allocation */

    perf.stats = gVsFlightStats;
    perf.yaw = gVsYawResponse;
    perf.pitch = gVsPitchResponse;
    perf.roll = gVsRollResponse;
    perf.limits = gVsSpeedLimits;
    perf.deltas = gVsSpeedDeltas;
    v = p * 968;
    u = (int)gPlayerFlights;
    flight = v + u;
    v = gFlightScale;
    u = 1250;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    i = (v << 12) / u;
    a = 1000;
    if (i < 0)
        i += 15;
    __asm__ volatile("" : "=r"(a) : "0"(a) : "memory"); /* FAKE(asm): reload object fields */
    u = gFlightScale;
    i >>= 4;
    gSpeedStep = i << 11;
    gAltitudeStep = i << 12;
    v = (u << 12) / a;
    u <<= 16;
    gAimWarningLimit = v;
    v = 6750;
    __asm__("" : "=r"(v) : "0"(v)); /* FAKE(asm): preserve load and argument order */
    u /= v;
    gStartSpeed = i;
    FLIGHT(0x16C) = 0;
    FLIGHT(0x164) = 0;
    FLIGHT(0x15C) = 0;
    FLIGHT(0x13C) = 0;
    FLIGHT(0x118) = 0;
    FLIGHT(0x30) = 1;
    FLIGHT(0x10C) = 4;
    FLIGHT(0x120) = 9000;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    v = i * 24576;
    FLIGHT(0x140) = v;
    gVsFlightRatio = u;
    if (v < 0)
        v += 255;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    u = gStartSpeed;
    FLIGHT(0x58) = v >> 8;
    FLIGHT(0x144) = u * 112640;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    v = u * 3;
    FLIGHT(0x14C) = u << 11;
    u = FLIGHT(0x24);
    FLIGHT(0x148) = v << 13;
    FLIGHT(0x134) = 999;
    FLIGHT(0x138) = 9999;
    v = u * 28;
    u = *((u8 *)&perf + v);
    v = FLIGHT(0x1C0);
    FLIGHT(0x44) = u;
    if (!v) {
        v = u << 1;
        FLIGHT(0x44) = v;
    } else {
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        if (FLIGHT(0x1C0) == 2) {
            v = FLIGHT(0x44);
            __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
            u = FLIGHT(0x44);
            v = ((unsigned)v >> 31) + u;
            v >>= 1;
            FLIGHT(0x44) = v;
        }
    }
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    FLIGHT(0x124) = FLIGHT(0x44);
    a = (int)&perf;
    if (FLIGHT(0x12C)) {
        u = FLIGHT(0x24);
        v = u * 28;
        v = *(int *)(a + v + 8);
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        u = FLIGHT(0x24);
        FLIGHT(0x184) = v;
        v = u * 28;
        v = *(u8 *)(a + v + 12);
        u = FLIGHT(0x24);
        FLIGHT(0x188) = v;
        FLIGHT(0x18C) = v - 20;
        v = u * 28;
        v = *(int *)(a + v + 16);
        u = FLIGHT(0x24);
        FLIGHT(0x178) = v;
        v = u * 28;
        a += v;
        v = *(int *)(a + 20);
        FLIGHT(0x180) = v;
        FLIGHT(0x17C) = v + 360;
        FLIGHT(0x190) = 960;
        FLIGHT(0x194) = 64;
        FLIGHT(0x198) = 32;
    } else {
        u = FLIGHT(0x24);
        v = u * 28;
        v = *(int *)(a + v + 8);
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        u = FLIGHT(0x24);
        FLIGHT(0x184) = v;
        FLIGHT(0x19C) = v;
        v = u * 28;
        v = *(u8 *)(a + v + 12);
        FLIGHT(0x188) = v;
        FLIGHT(0x1A0) = v;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        v = FLIGHT(0x188);
        u = FLIGHT(0x24);
        v -= 20;
        FLIGHT(0x18C) = v;
        FLIGHT(0x1A4) = v;
        v = u * 28;
        v = *(int *)(a + v + 16);
        u = FLIGHT(0x24);
        FLIGHT(0x178) = v;
        v = u * 28;
        a += v;
        v = *(int *)(a + 20);
        a = FLIGHT(0x184);
        FLIGHT(0x180) = v;
        FLIGHT(0x17C) = v + 360;
        v = a * 11;
        u = v * 28 - a;
        if (u < 0)
            u += 255;
        v = FLIGHT(0x188);
        FLIGHT(0x190) = u >> 8;
        u = v * 47;
        v = ((u << 2) - u) << 1;
        FLIGHT(0x194) = v / 256;
        v = FLIGHT(0x18C);
        u = v * 23;
        v = u << 2;
        u += v;
        u <<= 1;
        if (u < 0)
            u += 255;
        u >>= 8;
        FLIGHT(0x198) = u;
    }
    i = 0;
    b = (int)&perf;
    bias = 65535;
    speed = gStartSpeed;
    do {
        u = i << 1;
        v = u + flight;
        u += b;
        a = *(s16 *)(u + 0x1c0);
        u = FLIGHT(0x24);
        c = v + 0x1c8;
        v = u * 28;
        v = *(int *)(b + v + 4);
        a *= v;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        if (a < 0)
            a += bias;
        a >>= 16;
        a *= speed;
        __asm__("nop\n\tnop" : "=r"(a), "=r"(i) : "0"(a), "1"(i)); /* FAKE(asm): retain padding after mflo */
        u = i << 1;
        a /= 2048;
        *(s16 *)c = a;
        v = u + flight;
        u += b;
        a = *(s16 *)(u + 0x240);
        u = FLIGHT(0x24);
        c = v + 0x248;
        v = u * 28;
        v = *(int *)(b + v + 4);
        a *= v;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        if (a < 0)
            a += bias;
        a >>= 16;
        a *= speed;
        __asm__("nop\n\tnop" : "=r"(a), "=r"(i) : "0"(a), "1"(i)); /* FAKE(asm): retain padding after mflo */
        u = i << 1;
        a /= 2048;
        *(s16 *)c = a;
        v = u + flight;
        u += b;
        a = *(s16 *)(u + 0x2c0);
        u = FLIGHT(0x24);
        c = v + 0x2c8;
        v = u * 28;
        v = *(int *)(b + v + 4);
        a *= v;
        __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        if (a < 0)
            a += bias;
        a >>= 16;
        a *= speed;
        __asm__("nop\n\tnop" : "=r"(a), "=r"(i) : "0"(a), "1"(i)); /* FAKE(asm): retain padding after mflo */
        i++;
        a /= 2048;
        *(s16 *)c = a;
    } while (i < 64);
    i = 0;
    c = (int)&perf;
    speed = gStartSpeed;
    do {
        v = (i << 2) + flight;
        b = v + 0x368;
        v = (i << 1) + c;
        u = FLIGHT(0x24);
        a = *(s16 *)(v + 0x340);
        v = u * 28;
        v = *(int *)(c + v + 24);
        a = (a << 16) / v;
        a *= speed;
        __asm__("nop\n\tnop" : "=r"(a), "=r"(i) : "0"(a), "1"(i)); /* FAKE(asm): retain padding after mflo */
        i++;
        a /= 256;
        *(int *)b = a;
    } while (i < 24);
    i = 0;
    b = (int)&perf;
    a = gStartSpeed;
    do {
        v = i << 1;
        u = v + flight;
        v += b;
        v = *(s16 *)(v + 0x370);
        v *= a;
        __asm__("nop\n\tnop" : "=r"(v) : "0"(v)); /* FAKE(asm): retain padding after mflo */
        u += 0x348;
        *(s16 *)u = v / 256;
    } while (++i < 16);
    pitch = 106;
    params[0] = pitch;
    u = p ^ 1;
    params[1] = u * 96;
    right = p * 96;
    params[2] = right;
    i = 0;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    a = gFlightSoundBank;
    *(s16 *)(flight + 0x1B8) = playProgramVoice(a, i, 0, 36);
    __asm__ volatile("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    params[0] = pitch;
    u = p ^ 1;
    params[1] = u * 96;
    params[2] = right;
    i = 0;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    a = gFlightSoundBank;
    *(s16 *)(flight + 0x1BA) = playProgramVoice(a, i, 2, 40);
    FLIGHT(0x8C) = FLIGHT(0x5C);
    FLIGHT(0x90) = FLIGHT(0x60);
    FLIGHT(0x94) = FLIGHT(0x64);
    FLIGHT(0x58) = FLIGHT(0x140) / 256;
    computeVelocity((void *)(flight + 0x48));
    i = findFreeSmallObject();
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    v = i * 296;
    *(int *)(gSmallObjectActive + v) = 2;
    *(int *)(gSmallObjectTimer + v) = p;
}
