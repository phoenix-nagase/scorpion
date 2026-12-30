#include "types.h"

typedef struct {
    u8 pad0[0x48];
    int x, y, z, field54, speed, pitch, yaw, roll;
    int field68, pitchRate, yawRate, rollRate;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0xA4];
    int timer, rate;
} VsDebugSteering;
extern int gFlightButtons, gPressedButtons;
extern u16 gSecondFlightButtons, gSecondPressedButtons;
extern void updateFlightEffects(VsDebugSteering *, int);

extern void advancePosition(int *), retreatPosition(int *), launchMissile(void *);
extern void updateFlightAngles(int *, int *), computeVelocity(int *);

void steerDebugFlight(VsDebugSteering *src, int player) {
    /* FAKE(asm): preserve the original register allocation */
    register int slot __asm__("$19") = player;
    register VsDebugSteering *obj __asm__("$16") = src;
    register int held __asm__("$17");
    register int pressed __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int coord __asm__("$4");

    if (slot) {
        held = gSecondFlightButtons;
        pressed = gSecondPressedButtons;
    } else {
        held = gFlightButtons;
        pressed = gPressedButtons;
    }
    if (held & 0x8000) obj->rollRate -= 8192;
    if (held & 0x2000) obj->rollRate += 8192;
    if (held & 0x4000) obj->pitchRate += 4096;
    if (held & 0x1000) obj->pitchRate -= 4096;
    if (held & 0x10) advancePosition(&obj->x);
    if (held & 0x40) retreatPosition(&obj->x);
    if (held & 4) obj->yawRate -= 4096;
    if (held & 8) obj->yawRate += 4096;
    value = held & 32;
    __asm__("" : "=r"(value) : "0"(value) : "$3"); /* FAKE(asm): preserve load and argument order */
    temp = 0x100000;
    if (value) {
        value = obj->rate;
        value += temp;
        obj->rate = value;
        temp = 0xFF00000;
        if (value > temp) obj->rate = temp;
    }
    value = held & 128;
    temp = -0x100000;
    if (value) {
        value = obj->rate;
        value += temp;
        obj->rate = value;
        if (value < 0) obj->rate = 0;
    }
    value = held & 2;
    if (value) obj->timer = 4;
    value = pressed & 1;
    if (value) launchMissile(obj);
    updateFlightAngles(&obj->pitch, &obj->pitchRate);
    obj->savedPitch = obj->pitch;
    obj->savedYaw = obj->yaw;
    obj->savedRoll = obj->roll;
    value = obj->rate;
    if (value < 0) value += 255;
    obj->speed = value >> 8;
    computeVelocity(&obj->x);
    coord = obj->x;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (value < temp) {
        value = -0x1000000;
        if (coord >= 0) value = coord + value;
        else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = obj->x;
            temp = 0x8000000;
            value += temp;
        }
        obj->x = value;
    }
    coord = obj->z;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (value < temp) {
        value = -0x1000000;
        if (coord >= 0) value = coord + value;
        else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            value = obj->z;
            temp = 0x8000000;
            value += temp;
        }
        obj->z = value;
    }
    if (obj->timer) updateFlightEffects(obj, slot);
}
