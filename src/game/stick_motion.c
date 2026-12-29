#include "types.h"

typedef struct {
    u8 pad00[0x6C];
    int dx, dy, dz;
    u8 pad78[0xB8];
    int speed, maxSpeed, cruise, minSpeed, amplitude, thrust, brake;
    int roll, rollInput, pitch, pitchInput, yaw, yawInput;
    int nextRate;
    int rollMax, rollStep, rollReturn;
    int pitchMax, pitchStep, pitchReturn;
    int yawMax, yawStep, yawReturn;
    u8 padState[0x10];
    int boostState, boost;
} StickMotion;

extern int gSpeedStep;
extern int gFlightRule;
extern short gAccelerationRates[], gCoastRates[], gBrakeRates[];

void updateHitMotion(StickMotion *src) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int target __asm__("$4");
    register StickMotion *obj __asm__("$5");
    register int brake __asm__("$6");
    register int delta __asm__("$7");

    __asm__("" : "=r"(delta)); /* FAKE(asm): retail uses incoming a3 for boost when the fixed-speed rule skips delta calculation */
    value = gFlightRule;
    obj = src;
    if (value) {
        value = obj->cruise;
        temp = obj->speed;
        if (temp < value) {
            value = temp + 0x10000;
            temp = obj->cruise;
            obj->speed = value;
            if (value > temp) obj->speed = temp;
        } else {
            value = obj->speed - 0x10000;
            temp = obj->cruise;
            obj->speed = value;
            if (value < temp) obj->speed = temp;
        }
    } else {
        target = obj->thrust;
        delta = obj->speed;
        if (target) {
            value = gAccelerationRates[delta / gSpeedStep];
            value *= target;
            __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            temp = obj->maxSpeed;
            value += delta;
            obj->speed = value;
            if (value > temp) obj->speed = temp;
        } else {
            brake = obj->brake;
            if (brake) {
                temp = obj->speed;
                value = gBrakeRates[temp / gSpeedStep];
                value *= brake;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                temp -= value;
                value = obj->minSpeed;
                obj->speed = temp;
                if (temp < value) obj->speed = value;
            } else {
                value = obj->cruise;
                target = obj->speed;
                if (target < value) {
                    value = gCoastRates[target / gSpeedStep];
                    temp = obj->cruise;
                    value = (value << 8) + target;
                    obj->speed = value;
                    if (value > temp) obj->speed = temp;
                } else {
                    temp = obj->speed;
                    value = gCoastRates[temp / gSpeedStep];
                    temp -= value << 8;
                    value = obj->cruise;
                    obj->speed = temp;
                    if (temp < value) obj->speed = value;
                }
            }
        }
        delta = obj->speed - delta;
    }
    obj->rollInput -= 128;
    if (__builtin_abs(obj->rollInput) < 8) {
        temp = obj->roll;
        if (temp > 0) {
            value = obj->rollReturn;
            value = temp - value;
            obj->roll = value;
            if (value < 0) obj->roll = 0;
        } else {
            value = obj->roll;
            temp = obj->rollReturn;
            value += temp;
            obj->roll = value;
            if (value > 0) obj->roll = 0;
        }
    } else {
        temp = obj->rollInput;
        if (temp > 0) {
            value = obj->rollMax;
            target = value * temp;
            __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
            value = 127;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            target /= value;
            temp = obj->rollStep;
            value = obj->roll;
            value += temp;
            obj->roll = value;
            if (target < value) obj->roll = target;
        } else {
            temp = obj->rollMax;
            value = obj->rollInput;
            target = temp * value;
            __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
            value = 127;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            target /= value;
            temp = obj->rollStep;
            value = obj->roll;
            value -= temp;
            obj->roll = value;
            if (value < target) obj->roll = target;
        }
    }
    value = obj->dz;
    temp = obj->roll;
    value += temp;
    temp = obj->boostState;
    obj->dz = value;
    switch (temp) {
    case 0:
        value = 0x60000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        if (delta > value) {
            value = delta - 0x60000;
            obj->boost = value / 64;
        }
        else obj->boostState = 1;
        break;
    case 1:
        obj->boost -= 256;
        if (obj->boost < 0) {
            obj->boostState = 0;
            obj->boost = 0;
        }
        break;
    }
    obj->pitchInput -= 128;
    if (__builtin_abs(obj->pitchInput) < 8) {
        obj->boostState = 1;
        value = obj->pitch;
        if (value > 0) {
            temp = obj->pitchMax;
            value = obj->boost;
            temp *= value;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            if (temp < 0) temp += 4095;
            value = obj->pitchMax;
            target = (temp >> 12) + value;
            if (target < obj->pitch) obj->pitch = target;
            obj->pitch -= obj->pitchReturn;
            if (obj->pitch < 0) obj->pitch = 0;
        } else {
            temp = obj->pitchReturn;
            value += temp;
            obj->pitch = value;
            if (value > 0) obj->pitch = 0;
        }
    } else {
        value = obj->pitchMax;
        temp = obj->pitchInput;
        target = value * temp;
        __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
        value = 127;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        target /= value;
        if (temp > 0) {
            if (!obj->boostState) {
                value = obj->boost;
                value = target * value;
                __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
                if (value < 0) value += 4095;
                temp = obj->boost;
                target += value >> 12;
                if (temp < 0) temp += 255;
                value = obj->pitch;
                value = (temp >> 8) + value;
                obj->pitch = value;
            }
            obj->pitch += obj->pitchStep;
            if (target < obj->pitch) obj->pitch = target;
        } else {
            obj->boostState = 1;
            obj->pitch -= obj->pitchStep;
            if (obj->pitch < target) obj->pitch = target;
        }
    }
    obj->dx += obj->pitch;
    obj->yawInput -= 128;
    if (__builtin_abs(obj->yawInput) < 8) {
        temp = obj->yaw;
        if (temp > 0) {
            value = obj->yawReturn;
            value = temp - value;
            obj->yaw = value;
            if (value < 0) obj->yaw = 0;
        } else {
            value = obj->yaw;
            temp = obj->yawReturn;
            value += temp;
            obj->yaw = value;
            if (value > 0) obj->yaw = 0;
        }
    } else {
        temp = obj->yawInput;
        if (temp > 0) {
            value = obj->yawMax;
            target = value * temp;
            __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
            value = 127;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            target /= value;
            temp = obj->yawStep;
            value = obj->yaw;
            value += temp;
            obj->yaw = value;
            if (target < value) {
                value = obj->dz;
                obj->yaw = target;
                obj->dz = value + 128;
            }
        } else {
            temp = obj->yawMax;
            value = obj->yawInput;
            target = temp * value;
            __asm__("nop" : "=r"(target) : "0"(target)); /* FAKE(asm): retain padding after mflo */
            value = 127;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            target /= value;
            temp = obj->yawStep;
            value = obj->yaw;
            value -= temp;
            obj->yaw = value;
            if (value < target) {
                value = obj->dz;
                obj->yaw = target;
                obj->dz = value - 128;
            }
        }
    }
    obj->dy += obj->yaw;
}
