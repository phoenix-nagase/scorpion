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
    int field110, field114, step;
    int phase, timer, field124, height, control;
    u8 pad130[0x10];
    int rate;
    u8 pad144[0xC];
    int amplitude, field154, field158, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
    int spin;
    u8 padSpin[0x14];
    int drift;
    u8 padVoice[0x24];
    short engine, wind;
    u8 pad1BC[0x18C];
    short speedDelta[16];
    int speedLimit[24];
} VersusCrashMotion;

extern int gPitchSector, gYawSector, gRollAngle;
extern short gRollDeltaY[], gRollDeltaX[];
extern int lookupCosQ12(int);
extern int lookupSinQ12(int);

extern signed char gPitchAmplitude[];

extern void setScaledVoiceVolume(int, int, int);
extern void queuePositionedSound(int *, int);
extern void spawnObjectGlow(VersusCrashMotion *);

void updateCrashMotion(VersusCrashMotion *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int left __asm__("$5");
    register int right __asm__("$6");
    register int angle __asm__("$4");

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
            value = obj->drift;
            temp = obj->phase;
            obj->dy = value;
            value = obj->spin;
            obj->dx = 0;
            obj->dz = value;
            value = ((unsigned)temp >> 31) + temp;
            if (temp == ((value >> 1) << 1)) spawnObjectGlow(obj);
        } else {
            obj->pitch = obj->savedPitch;
            obj->yaw = obj->savedYaw;
            obj->roll = obj->savedRoll;
        }
        obj->blue = obj->green = obj->red = 128;
        value = gRollDeltaY[gRollAngle / 256];
        obj->dy = value + obj->dy;
        value = gRollDeltaX[gRollAngle / 256];
        obj->dx = value + obj->dx;
        value = obj->speedDelta[gPitchSector];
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
        obj->dx += obj->shakeX;
        obj->dy += obj->shakeY;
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
