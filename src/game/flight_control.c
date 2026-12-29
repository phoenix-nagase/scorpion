#include "types.h"

typedef struct {
    u8 pad00[0x44];
    int health, x, y, z, field54, speed, pitch, yaw, roll, field68;
    int dx, dy, dz;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0x74];
    int state;
    int field110, phase, timer, field11C, height;
    u8 pad124[0xC];
    int rate;
    u8 pad134[0x1C];
    int red, shakeX, green, shakeY, blue;
} PlayerMotion;

extern short gPitchSpeedDelta[];
extern int gPitchSector, gYawSector, gRollAngle;
extern short gRollDeltaY[], gRollDeltaX[];
extern void updateHitMotion(PlayerMotion *);

extern int gAltitudeStep;
extern int gAltitudeSpeedLimits[];
extern void readPlayerFlightInput(int);

void processFlightControl(PlayerMotion *obj, int slot) {
    volatile int pad[2]; /* FAKE(pad): preserve the stack frame */
    /* FAKE(asm): preserve the original register allocation */
    register int sector __asm__("$4");
    register int *limit __asm__("$3");
    register int angle __asm__("$4");
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = obj->pitch;
    value -= 0x5A000;
    temp = 0xB3FFF;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = (unsigned)temp < (unsigned)value;
    angle = slot;
    if (!temp) {
        value = obj->yaw;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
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
        value = obj->yaw;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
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
    readPlayerFlightInput(angle);
    updateHitMotion(obj);
    sector = gRollAngle;
    if (sector < 0) sector += 255;
    __asm__("" : "=r"(sector) : "0"(sector)); /* FAKE(asm): preserve load and argument order */
    sector >>= 8;
    __asm__("" : "=r"(sector) : "0"(sector)); /* FAKE(asm): preserve load and argument order */
    if (sector != 0 && sector != 15) {
        value = gRollDeltaY[sector];
        obj->dy = value + obj->dy;
        value = gRollDeltaX[sector];
        obj->dx = value + obj->dx;
    }
    angle = gPitchSpeedDelta[gPitchSector];
    value = obj->rate;
    angle = (angle << 8) + value;
    value = obj->y;
    temp = gAltitudeStep;
    value = -value / temp;
    obj->rate = angle;
    temp = (int)gAltitudeSpeedLimits;
    limit = (int *)((value << 2) + temp);
    if (angle < 0) angle += 0x1FFFF;
    value = *limit;
    if (value >= (angle >> 17)) {
        obj->state = 1;
        obj->shakeY = 0;
    }
}
