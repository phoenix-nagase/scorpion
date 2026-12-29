#include "types.h"

typedef struct {
    u8 pad00[0x5C];
    int pitch, yaw, roll, field68, dx, dy, dz;
    u8 pad78[0xE4];
    int rollRate, rollInput, pitchRate, pitchInput, yawRate, yawInput;
    int correction, rollMax, rollStep, rollReturn;
    int pitchMax, pitchStep, pitchReturn;
    int yawMax, yawStep, yawReturn;
    int scale, speed, field194, direction;
} VersusAutoLevel;

extern int gPitchInputScale;
extern void updateFlightAngles(int *, int *);
extern void dampPitchRate(VersusAutoLevel *);
extern void dampRollRate(VersusAutoLevel *);
extern void levelPitch(VersusAutoLevel *);

void updateRollControl(VersusAutoLevel *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int target __asm__("$4");

    value = obj->rollInput;
    temp = value - 128;
    obj->rollInput = temp;
    if (__builtin_abs(temp) >= 8) {
        value = obj->direction;
        if (value) goto rolling; /* FAKE(goto): preserve the existing direction when rolling */
        obj->direction = temp > 0 ? 1 : -1;
    }
    value = obj->direction;
    if (!value) {
        temp = obj->rollRate;
        if (temp > 0) {
            value = obj->rollReturn;
            value = temp - value;
            obj->rollRate = value;
            if (value < 0) obj->rollRate = 0;
        } else {
            value = obj->rollRate;
            temp = obj->rollReturn;
            value += temp;
            obj->rollRate = value;
            if (value > 0) obj->rollRate = 0;
        }
    } else {
rolling:
        if (value > 0) {
            value = obj->rollRate + obj->rollStep;
            temp = obj->rollMax;
            obj->rollRate = value;
            if (temp < value) obj->rollRate = temp;
        } else {
            value = obj->rollRate - obj->rollStep;
            temp = obj->rollMax;
            obj->rollRate = value;
            temp = -temp;
            if (value < temp) obj->rollRate = temp;
        }
    }
    obj->roll += obj->rollRate;
    obj->pitchInput -= 128;
    if (__builtin_abs(obj->pitchInput) < 8) {
        dampPitchRate(obj);
    } else {
        temp = obj->pitchMax;
        value = obj->pitchInput;
        target = temp * value;
        __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
        value = 127;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        target /= value;
        value = obj->pitchRate;
        temp = obj->pitchStep;
        if (__builtin_abs(value - target) < temp) {
            obj->pitchRate = target;
        } else {
            temp = obj->pitchRate;
            value = temp < target;
            if (value) {
                value = temp + obj->pitchStep;
                obj->pitchRate = value;
            } else obj->pitchRate -= obj->pitchStep;
        }
    }
    temp = obj->pitchRate;
    value = gPitchInputScale;
    temp *= value;
    __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
    if (temp < 0) temp += 255;
    value = obj->dx;
    value = (temp >> 8) + value;
    obj->dx = value;
    if (__builtin_abs(obj->pitchInput) < 8 && __builtin_abs(obj->rollInput) < 8) {
        levelPitch(obj);
    } else {
        dampRollRate(obj);
    }
    obj->pitch += obj->correction;
    if (obj->dx || obj->dy || obj->dz) updateFlightAngles(&obj->pitch, &obj->dx);
}
