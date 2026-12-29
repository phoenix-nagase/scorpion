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

void updatePitchControl(VersusAutoLevel *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int target __asm__("$4");
    register int bank __asm__("$5");
    register int maxRate __asm__("$6");

    obj->direction = 0;
    dampPitchRate(obj);
    obj->dx += obj->pitchRate;
    value = obj->pitchInput;
    temp = obj->pitch;
    target = value - 128;
    temp -= 0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    obj->pitchInput = target;
    if ((unsigned)temp <= (unsigned)value) {
        value = -target;
        obj->pitchInput = value;
    }
    if (__builtin_abs(obj->pitchInput) < 8) {
        if (__builtin_abs(obj->rollInput - 128) < 8) levelPitch(obj);
        else dampRollRate(obj);
    } else {
        value = obj->pitchMax;
        temp = obj->pitchInput;
        target = value * temp;
        __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
        value = 127;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        target /= value;
        if (temp > 0) {
            obj->correction += obj->speed;
            if (target < obj->correction) obj->correction = target;
        } else {
            obj->correction -= obj->speed;
            if (obj->correction < target) obj->correction = target;
        }
    }
    temp = obj->correction;
    value = gPitchInputScale;
    temp *= value;
    __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
    if (temp < 0) temp += 255;
    value = obj->pitch;
    value = (temp >> 8) + value;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    temp = (value & 0xFFF) * 3;
    obj->pitch = (temp * 15) << 3;
    obj->rollInput -= 128;
    if (__builtin_abs(obj->rollInput) < 8) {
        temp = obj->yawRate;
        if (temp > 0) {
            value = obj->yawReturn;
            value = temp - value;
            obj->yawRate = value;
            if (value < 0) obj->yawRate = 0;
        } else {
            value = obj->yawRate;
            temp = obj->yawReturn;
            value += temp;
            obj->yawRate = value;
            if (value > 0) obj->yawRate = 0;
        }
    } else {
        temp = obj->yawMax;
        value = obj->rollInput;
        target = temp * value;
        __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
        value = 127;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        target /= value;
        value = obj->yawRate;
        temp = obj->yawStep;
        if (__builtin_abs(value - target) < temp) {
            obj->yawRate = target;
        } else {
            temp = obj->yawRate;
            value = temp < target;
            if (value) {
                value = temp + obj->yawStep;
                obj->yawRate = value;
            } else obj->yawRate -= obj->yawStep;
        }
    }
    temp = obj->yawRate;
    value = gPitchInputScale;
    temp *= value;
    __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
    if (temp < 0) temp += 255;
    value = obj->yaw;
    value = (temp >> 8) + value;
    temp = obj->pitch;
    obj->yaw = value;
    temp -= 0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp <= (unsigned)value) {
        temp = obj->yawRate;
        value = temp * 11;
        temp = obj->yawMax;
        value <<= 14;
        value /= temp;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        target = value - 0x800;
        value = obj->roll;
        temp = value / temp;
        target &= 0xFFF;
        bank = target;
    } else {
        temp = obj->yawRate;
        value = temp * 11;
        temp = obj->yawMax;
        value <<= 14;
        value /= temp;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        target = value & 0xFFF;
        value = obj->roll;
        temp = value / temp;
        bank = target;
        if (target >= 0x800) bank = -((target - 0x800) ^ 0x7FF);
        if (temp >= 0x800) temp = -(((temp - 0x800) & 0xFFF) ^ 0x7FF);
    }
    maxRate = obj->rollMax;
    value = bank - temp;
    value = maxRate < __builtin_abs(value);
    if (!value) {
        value = obj->rollRate;
        value = maxRate < value;
        if (!value) goto narrow; /* FAKE(goto): retain shared roll update paths */
    }
    {
        value = bank < temp;
        if (value) {
            value = obj->rollMax;
            target = obj->rollStep;
            temp = obj->rollRate;
            value = -(value + target);
            if (temp < value) {
                value = temp + target;
                obj->rollRate = value;
            } else {
                value = obj->rollRate - obj->rollStep;
                temp = obj->rollMax;
                obj->rollRate = value;
                temp = -temp;
                if (value < temp) obj->rollRate = temp;
            }
        } else {
            value = obj->rollMax;
            target = obj->rollStep;
            temp = obj->rollRate;
            value += target;
            if (temp > value) {
                value = temp - target;
                obj->rollRate = value;
            } else {
                value = obj->rollRate + obj->rollStep;
                temp = obj->rollMax;
                obj->rollRate = value;
                if (value > temp) obj->rollRate = temp;
            }
        }
        obj->roll += obj->rollRate;
        goto finish; /* FAKE(goto): retain shared roll update paths */
    }
narrow:
    value = bank - temp;
    if (__builtin_abs(value) > 64) {
        value = bank < temp;
        if (value) {
            value = obj->rollMax;
            temp = *(volatile int *)&obj->rollMax; /* FAKE(expr): retain the second limit load */
            target = obj->rollStep;
            value = ((unsigned)value >> 31) + temp;
            value >>= 1;
            temp = obj->rollRate;
            value = -(value + target);
            if (temp < value) {
                value = temp + target;
                goto adjust; /* FAKE(goto): retain shared roll update paths */
            } else {
                target = obj->rollRate;
                value = obj->rollStep;
                target -= value;
                value = obj->rollMax;
                obj->rollRate = target;
                value = -value / 2;
                if (target < value) obj->rollRate = value;
            }
        } else {
            value = obj->rollMax;
            temp = *(volatile int *)&obj->rollMax; /* FAKE(expr): retain the second limit load */
            target = obj->rollStep;
            value = ((unsigned)value >> 31) + temp;
            temp = obj->rollRate;
            value = (value >> 1) + target;
            if (temp > value) {
                value = temp - target;
                goto adjust; /* FAKE(goto): retain shared roll update paths */
            } else {
                value = obj->rollStep;
                target = obj->rollMax;
                temp += value;
                value = *(volatile int *)&obj->rollMax; /* FAKE(expr): retain the second limit load */
                value = ((unsigned)value >> 31) + target;
                value >>= 1;
                obj->rollRate = temp;
                if (value < temp) {
                    value = ((unsigned)target >> 31) + target;
                    value >>= 1;
adjust:
                    obj->rollRate = value;
                }
            }
        }
        obj->roll += obj->rollRate;
    } else {
        obj->rollRate = 0;
        temp = target * 3;
        obj->roll = (temp * 15) << 3;
    }
finish:
    if (obj->dx || obj->dy || obj->dz) updateFlightAngles(&obj->pitch, &obj->dx);
}
