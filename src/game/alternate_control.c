#include "types.h"

typedef struct {
    int type, pad04[8], model, pad28[3], active;
    u8 pad38[0x14];
    int y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xA4];
    int state;
    u8 pad110[0x20];
    int rate;
    u8 pad134[0x28];
    int shakeY;
} AltFlight;

extern int gPitchSector, gYawSector, gRollAngle, gAltitudeStep;
extern int gPitchInputScale, gRollInputScale, gInputDistance;
extern void readPlayerFlightInput(int);
extern void updateAlternateSpeed(AltFlight *);
extern void updatePitchControl(AltFlight *);
extern void updateRollControl(AltFlight *);
extern void updateManualControl(AltFlight *);
extern int gsLengthRoot(int);

extern int gAltitudeSpeedLimits[];
extern int gInputTarget, gInputTargetDepth;
extern AltFlight *gFlightObjects[];
extern int gInputDepths[];
extern short gInputScreenX[], gInputScreenY[];

void processAlternateFlightControl(AltFlight *src, int player) {
    /* FAKE(asm): preserve the original register allocation */
    register AltFlight *obj __asm__("$16") = src;
    register int slot __asm__("$17") = player;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int dist __asm__("$6");
    register int type __asm__("$7");
    register AltFlight **list __asm__("$8");
    register AltFlight *other __asm__("$3");
    register int *limit __asm__("$4");

    gInputTarget = -1;
    gInputTargetDepth = 0x100000;
    b = 1;
    list = gFlightObjects;
    type = 1;
    do {
        other = list[b];
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        if (!other->active) continue;
        value = b * 3;
        a = value << 2;
        dist = *(int *)((char *)gInputDepths + a);
        if (dist >= 0x4000 || other->type != type || other->model >= 32) continue;
        value = *(short *)((char *)gInputScreenX + a) - 160;
        if (__builtin_abs(value) >= 160) continue;
        value = *(short *)((char *)gInputScreenY + a) - 120;
        if (__builtin_abs(value) >= 120) continue;
        value = gInputTargetDepth;
        value = dist < value;
        if (!value) continue;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = *(int *)((char *)gInputDepths + a);
        gInputTarget = b;
        gInputTargetDepth = value;
    } while (++b < 64);

    temp = gInputTarget;
    if (temp > 0) {
        value = temp * 3;
        a = value << 2;
        b = *(short *)((char *)gInputScreenX + a) - 160;
        if (__builtin_abs(b) < 160) {
            a = *(short *)((char *)gInputScreenY + a) - 120;
            if (__builtin_abs(a) < 120) {
                value = b * b;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                a *= a;
                __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
                value = gsLengthRoot(value + a) << 8;
                temp = 200;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                value /= temp;
                goto scale; /* FAKE(goto): share the control path */
            }
        }
    }
    value = 256;
scale:
    gInputDistance = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    temp = gInputDistance;
    value = 636;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp <<= 8;
    value = temp / value;
    gPitchInputScale = value + 153;
    value = 1260;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    gRollInputScale = temp + 204;

    temp = obj->pitch;
    temp -= 0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = (unsigned)value < (unsigned)temp;
    temp = 360;
    if (!value) {
        value = obj->yaw;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        gYawSector = (value + 0x800) & 0xFFF;
        value = obj->pitch / temp;
        gPitchSector = ((value - 0x400) & 0x7FF) ^ 0x7FF;
        value = obj->roll / temp;
        value += 0x800;
    } else {
        value = obj->yaw;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        gYawSector = value & 0xFFF;
        value = obj->pitch / temp;
        gPitchSector = (value + 0x400) & 0x7FF;
        value = obj->roll / temp;
    }
    gRollAngle = value & 0xFFF;
    readPlayerFlightInput(slot);
    updateAlternateSpeed(obj);
    value = gPitchSector;
    if (value >= 0x200) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gPitchSector;
        if (value < 0x600) {
            value = gRollAngle - 0x200;
            if ((unsigned)value <= 0xC00) goto roll; /* FAKE(goto): share the control path */
            updatePitchControl(obj);
            goto done; /* FAKE(goto): share the control path */
        }
        value = gPitchSector;
        if (value < 0x700) {
            value = gRollAngle - 0x400;
            if ((unsigned)value <= 0x800) {
roll:
                updateRollControl(obj);
                goto done; /* FAKE(goto): share the control path */
            }
        }
    }
    updateManualControl(obj);
done:
    value = obj->pitch;
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value /= a;
    obj->pitch = (value & 0xFFF) * 360;
    value = obj->yaw / a;
    obj->yaw = (value & 0xFFF) * 360;
    value = obj->roll / a;
    obj->roll = (value & 0xFFF) * 360;
    value = obj->y;
    temp = gAltitudeStep;
    value = -value / temp;
    temp = (int)gAltitudeSpeedLimits;
    limit = (int *)((value << 2) + temp);
    temp = obj->rate;
    if (temp < 0) temp += 0x1FFFF;
    value = *limit;
    if (value >= (temp >> 17)) {
        obj->state = 1;
        obj->shakeY = 0;
    }
}
