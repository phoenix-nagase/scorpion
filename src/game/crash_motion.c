#include "types.h"

typedef struct {
    u8 pad00[0x28];
    int frame;
    u8 pad2C[0x18];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    int field98, vx, vy, vz;
    u8 padA8[0x64];
    int state;
    int step, phase, timer, field11C, height;
    u8 pad124[0xC];
    int rate;
    u8 pad134[0xC];
    int amplitude, field144, field148, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
    int spin;
    u8 padSpin[0x14];
    int drift;
    u8 padVoice[0x24];
    short engine, wind;
} CrashMotion;

extern short gPitchSpeedDelta[];
extern int gPitchSector, gYawSector, gRollAngle;
extern short gRollDeltaY[], gRollDeltaX[];
extern int lookupCosQ12(int);
extern int lookupSinQ12(int);

extern signed char gPitchAmplitude[];

extern void setScaledVoiceVolume(int, int, int);
extern void queuePositionedSound(int *, int);
extern void createObjectGlow(CrashMotion *);

void updateCrashMotion(CrashMotion *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int left __asm__("$5");
    register int right __asm__("$6");
    register int angle __asm__("$4");
    register int roll __asm__("$17");

    if (obj->height < -0x50000) {
        if (obj->health <= 0) {
            value = obj->drift;
            if (value) {
                if (value < 0) value += 512;
                else value -= 512;
                obj->drift = value;
            }
            obj->spin += 128;
            if (obj->spin > 0x4000) obj->spin = 0x4000;
            obj->dy = obj->drift;
            obj->dz = obj->spin;
            value = obj->drift;
            obj->dx = 0;
            if (!value) {
                value = obj->pitch;
                value -= 0x5A000;
                temp = 0xB3FFF;
                __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                temp = (unsigned)temp < (unsigned)value;
                if (!temp) {
                    temp = 360;
                    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                    value = obj->roll / temp;
                    roll = value + 0x800;
                    roll &= 0xFFF;
                } else {
                    temp = 360;
                    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
                    value = obj->roll / temp;
                    roll = value & 0xFFF;
                }
                value = -lookupCosQ12(roll);
                obj->dx = value / 2;
                value = lookupSinQ12(roll);
                temp = ((unsigned)value >> 31) + value;
                obj->dy = temp >> 1;
            }
            temp = obj->phase;
            value = ((unsigned)temp >> 31) + temp;
            if (temp == ((value >> 1) << 1)) createObjectGlow(obj);
        } else {
            obj->pitch = obj->savedPitch;
            obj->yaw = obj->savedYaw;
            obj->roll = obj->savedRoll;
        }
        obj->blue = obj->green = obj->red = 128;
        value = gRollDeltaY[gRollAngle / 256];
        obj->vy = value + obj->vy;
        value = gRollDeltaX[gRollAngle / 256];
        obj->vx = value + obj->vx;
        value = gPitchSpeedDelta[gPitchSector];
        temp = obj->rate;
        value = (value << 8) + temp;
        obj->rate = value;
        if (value < 0) obj->rate = 0;
        value = gPitchAmplitude[gPitchSector];
        temp = obj->amplitude;
        value <<= 8;
        if (temp != value) {
            int amount;
            if (temp < value) amount = temp + 2;
            else amount = *(volatile int *)&obj->amplitude - 8; /* FAKE(expr): reload the amplitude */
            value = amount;
            obj->amplitude = value;
        }
        value = lookupCosQ12(gRollAngle);
        temp = obj->amplitude;
        value = -value * temp;
        __asm__("nop\n\tnop"); /* FAKE(asm): retain padding after mflo */
        if (value < 0) value += 255;
        angle = gRollAngle;
        obj->shakeX = value >> 8;
        value = lookupSinQ12(angle);
        temp = obj->amplitude;
        value *= temp;
        __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
        obj->shakeY = value / 256;
        obj->vx += obj->shakeX;
        obj->vy += obj->shakeY;
    } else {
        left = 0;
        value = obj->step;
        angle = obj->engine;
        right = 0;
        __asm__("" : "=r"(right), "=r"(left) : "0"(right), "1"(left)); /* FAKE(asm): preserve load and argument order */
        obj->step = value + 1;
        setScaledVoiceVolume(angle, left, right);
        setScaledVoiceVolume(obj->wind, 0, 0);
        queuePositionedSound(&obj->x, 19);
        obj->rate = 0;
        obj->frame = 0;
        obj->amplitude = 0;
    }
}
