#include "types.h"

typedef struct {
    u8 pad00[0x44];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0x74];
    int state;
    u8 pad110[0xC];
    int phase, timer, field124, height, control;
    u8 pad130[0x10];
    int rate;
    u8 pad144[0xC];
    int amplitude, field154, field158, direction;
    int red, shakeX, green, shakeY, blue, nextRate;
    u8 pad178[0x1D0];
    short speedDelta[16];
    int speedLimit[24];
} VersusTurnMotion;

extern int gPitchSector, gYawSector, gRollAngle;
extern short gRollDeltaY[], gRollDeltaX[];
extern void updateHitMotion(VersusTurnMotion *);
extern int lookupCosQ12(int);
extern int lookupSinQ12(int);

extern signed char gPitchAmplitude[];

void applyFlightTurn(VersusTurnMotion *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int angle __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = obj->pitch;
    value -= 0x5A000;
    temp = 0xB3FFF;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = (unsigned)temp < (unsigned)value;
    if (!temp) {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->yaw / temp;
        value = (value + 0x880) & 0xFFF;
        if (value < 0) value += 255;
        gYawSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->pitch / temp;
        value = (value - 0x480) & 0xFFF;
        if (value < 0) value += 255;
        gPitchSector = (value >> 8) ^ 7;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->roll / temp;
        value += 0x800;
    } else {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->yaw / temp;
        value = (value + 0x80) & 0xFFF;
        if (value < 0) value += 255;
        gYawSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->pitch / temp;
        value = (value + 0x480) & 0xFFF;
        if (value < 0) value += 255;
        gPitchSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->roll / temp;
    }
    gRollAngle = value & 0xFFF;
    obj->blue = obj->green = obj->red = 128;
    updateHitMotion(obj);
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
        if (temp < value) amount = temp + 4;
        else amount = *(volatile int *)&obj->amplitude - 16; /* FAKE(expr): reload the previous amplitude */
        value = amount;
        obj->amplitude = value;
    }
    value = lookupCosQ12(gRollAngle);
    temp = obj->amplitude;
    value = -value * temp;
    __asm__("nop\n\tnop"); /* FAKE(asm): retain padding after mflo */
    if (value < 0) value += 511;
    angle = gRollAngle;
    obj->shakeX = value >> 9;
    value = lookupSinQ12(angle);
    temp = obj->amplitude;
    value *= temp;
    __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    obj->shakeY = value / 512;
    obj->dx += obj->shakeX;
    obj->dy += obj->shakeY;
}
