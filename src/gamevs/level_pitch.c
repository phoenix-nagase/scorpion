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

void levelPitch(VersusAutoLevel *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int pitch __asm__("$5");

    temp = obj->pitch;
    if (__builtin_abs(temp - 0xB4000) < 128) goto level; /* FAKE(goto): share the neutral-pitch path */
    value = temp;
    if (temp < 0) value = -value;
    if (value < 128) {
level:
        obj->correction = 0;
        return;
    }
    pitch = obj->pitch;
    temp = -0x5A000;
    value = 0xB3FFF;
    temp = pitch + temp;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)temp <= (unsigned)value) {
        if (pitch > 0xB4000) {
            value = 360;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            value = pitch / value;
            temp = value - 0x800;
            value = obj->scale;
            temp *= value;
            __asm__("nop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            temp = -temp;
            temp = temp / 512 - 360;
        } else {
            value = obj->pitch;
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value /= temp;
            temp = value - 0x400;
            goto positive; /* FAKE(goto): share both positive corrections */
        }
    } else {
        temp = obj->pitch;
        if (temp < 0xB4000) {
            value = 360;
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            value = temp / value;
            temp = obj->scale;
            temp = value * temp;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            temp = -temp;
            temp = temp / 512 - 360;
        } else {
            value = obj->pitch;
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value /= temp;
            temp = value - 0xC00;
positive:
            value = obj->scale;
            temp = ((temp & 0x3FF) ^ 0x3FF) * value;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            temp = temp / 512 + 360;
        }
    }
    if (__builtin_abs(obj->correction - temp) < 64) {
        obj->correction = temp;
    } else {
        pitch = obj->correction;
        value = pitch < temp;
        if (value) {
            value = pitch + obj->speed;
            obj->correction = value;
        } else obj->correction -= obj->speed;
    }
}
