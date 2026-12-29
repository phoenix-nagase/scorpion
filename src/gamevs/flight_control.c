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
    u8 pad144[0x1C];
    int red, shakeX, green, shakeY, blue;
    u8 pad174[0x1D4];
    short speedDelta[16];
    int speedLimit[24];
} VersusPlayerMotion;

extern int gPitchSector, gYawSector, gRollAngle;
extern short gRollDeltaY[], gRollDeltaX[];
extern void updateHitMotion(VersusPlayerMotion *);

extern int gAltitudeStep;
extern void readPlayerFlightInput(int);

void processFlightControl(int slot, VersusPlayerMotion *obj) {
    volatile int pad[2]; /* FAKE(pad): preserve the stack frame */
    /* FAKE(asm): preserve the original register allocation */
    register int sector __asm__("$5");
    register int *limit __asm__("$3");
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
    readPlayerFlightInput(slot);
    updateHitMotion(obj);
    sector = gRollAngle;
    if (sector < 0) sector += 255;
    __asm__("" : "=r"(sector) : "0"(sector)); /* FAKE(asm): preserve load and argument order */
    sector >>= 8;
    __asm__("" : "=r"(sector) : "0"(sector)); /* FAKE(asm): preserve load and argument order */
    if (sector != 0 && sector != 15) {
        angle = sector << 1;
        value = *(short *)((char *)gRollDeltaY + angle);
        obj->dy = value + obj->dy;
        value = *(short *)((char *)gRollDeltaX + angle);
        value = value + obj->dx;
        obj->dx = value;
    } else {
        temp = gRollAngle;
        if (temp < 0x800) {
            value = gRollDeltaY[sector];
            temp = value * temp;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            if (temp < 0) temp += 255;
            value = obj->dy;
            value = (temp >> 8) + value;
            obj->dy = value;
            value = sector << 1;
            temp = *(short *)((char *)gRollDeltaX + value);
            value = gRollAngle;
            temp *= value;
            __asm__("nop\n\tnop" : "=r"(temp) : "0"(temp)); /* FAKE(asm): retain padding after mflo */
            if (temp < 0) temp += 255;
            value = obj->dx;
            value = (temp >> 8) + value;
            obj->dx = value;
        } else {
            angle = gRollDeltaY[sector];
            temp = gRollAngle;
            value = 4096 - temp;
            angle *= value;
            __asm__("nop\n\tnop" : "=r"(angle) : "0"(angle)); /* FAKE(asm): retain padding after mflo */
            if (angle < 0) angle += 255;
            value = obj->dy;
            value = (angle >> 8) + value;
            obj->dy = value;
            value = sector << 1;
            angle = *(short *)((char *)gRollDeltaX + value);
            temp = gRollAngle;
            value = 4096 - temp;
            angle *= value;
            __asm__("nop\n\tnop" : "=r"(angle) : "0"(angle)); /* FAKE(asm): retain padding after mflo */
            if (angle < 0) angle += 255;
            value = obj->dx;
            value = (angle >> 8) + value;
            obj->dx = value;
        }
    }
    angle = obj->speedDelta[gPitchSector];
    value = obj->rate;
    angle = (angle << 8) + value;
    value = obj->y;
    temp = gAltitudeStep;
    value = -value / temp;
    obj->rate = angle;
    value = (value << 2) + (int)obj;
    limit = (int *)(value + 0x368);
    if (angle < 0) angle += 0x1FFFF;
    value = *limit;
    if (value >= (angle >> 17)) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        obj->state = 1;
        obj->shakeY = 0;
    }
}
