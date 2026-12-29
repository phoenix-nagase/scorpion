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
extern void setScaledVoiceVolume(int, int, int);
extern void stopSoundCue(int);
extern void updateFlightAngles(int *, int *);
extern void updateCrashMotion(VersusCrashMotion *);
extern void spawnObjectTrail(VersusCrashMotion *);
extern void spawnMovingGlow(VersusCrashMotion *);

void updateFlightState8(VersusCrashMotion *obj, int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");

    obj->vx = obj->vy = obj->vz = 0;
    obj->dx = obj->dy = obj->dz = 0;
    stopSoundCue(6);
    stopSoundCue(10);
    setScaledVoiceVolume(obj->engine, 0, 0);
    setScaledVoiceVolume(obj->wind, 0, 0);
    value = obj->savedPitch;
    value -= 0x5A000;
    temp = 0xB3FFF;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    temp = (unsigned)temp < (unsigned)value;
    if (!temp) {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedYaw / temp;
        value = (value + 0x880) & 0xFFF;
        if (value < 0) value += 255;
        gYawSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedPitch / temp;
        value = (value - 0x480) & 0xFFF;
        if (value < 0) value += 255;
        gPitchSector = (value >> 8) ^ 7;
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedRoll / temp;
        value += 0x800;
    } else {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedYaw / temp;
        value = (value + 0x80) & 0xFFF;
        if (value < 0) value += 255;
        gYawSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedPitch / temp;
        value = (value + 0x480) & 0xFFF;
        if (value < 0) value += 255;
        gPitchSector = (value >> 8);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->savedRoll / temp;
    }
    gRollAngle = value & 0xFFF;
    switch (obj->step) {
    case 0:
        updateCrashMotion(obj);
        break;
    case 1:
        temp = 25;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->phase;
        temp = value % temp;
        if (!temp) spawnObjectTrail(obj);
        value = obj->phase;
        temp = 10;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) spawnMovingGlow(obj);
        if (obj->height < -0x50000) {
            obj->y += obj->amplitude;
            obj->amplitude += 512;
        } else {
            obj->rate = 0;
            obj->frame = 0;
            obj->amplitude = 0;
        }
        break;
    }
    updateFlightAngles(&obj->pitch, &obj->dx);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
}
