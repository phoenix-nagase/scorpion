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

extern int gPitchSector, gYawSector, gRollAngle;
extern void setScaledVoiceVolume(int, int, int);
extern void stopSoundCue(int);
extern void updateFlightAngles(int *, int *);
extern void updateCrashMotion(CrashMotion *);
extern void createObjectTrail(CrashMotion *);
extern void createVerticalObjectGlow(CrashMotion *);
extern void createObjectGlow(CrashMotion *);
extern int gFlightRule;
extern int getTerrainHeight(int *);

void updateFlightState8(CrashMotion *obj, int slot) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");

    obj->vx = obj->vy = obj->vz = 0;
    obj->dx = obj->dy = obj->dz = 0;
    setScaledVoiceVolume(obj->engine, 0, 0);
    setScaledVoiceVolume(obj->wind, 0, 0);
    stopSoundCue(6);
    stopSoundCue(10);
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
        if (gFlightRule == 2) {
            value = getTerrainHeight(&obj->x);
            if (value < 0 && !(value & 3)) {
                temp = obj->savedPitch;
                if (temp > 0xB4000) {
                    obj->height = -0x51000;
                } else {
                    /* FAKE(asm): preserve the pitch register */
                    register int initial __asm__("$2");
                    value = temp >= 0x5A000;
                    if (!value) initial = 0x13B000;
                    else {
                        __asm__(""); /* FAKE(asm): preserve load and argument order */
                        initial = 0xE1000;
                    }
                    obj->savedPitch = initial;
                    obj->pitch = initial;
                    temp = obj->phase;
                    value = ((unsigned)temp >> 31) + temp;
                    if (temp == ((value >> 1) << 1)) createObjectGlow(obj);
                    break;
                }
            }
        }
        updateCrashMotion(obj);
        break;
    case 1:
        temp = 25;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = obj->phase;
        temp = value % temp;
        if (!temp) createObjectTrail(obj);
        value = obj->phase;
        temp = 10;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        temp = value % temp;
        if (!temp) createVerticalObjectGlow(obj);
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
    updateFlightAngles(&obj->savedPitch, &obj->vx);
    updateFlightAngles(&obj->pitch, &obj->dx);
}
