#include "types.h"

typedef struct {
    u8 pad0[0x48];
    int x, y, z, field54, speed, pitch, yaw, roll;
    int field68, pitchRate, yawRate, rollRate;
    u8 pad78[0x14];
    int savedPitch, savedYaw, savedRoll;
    u8 pad98[0x94];
    int timer, rate;
} DebugSteering;
extern int gFlightButtons, gPressedButtons;
extern void toggleViewTarget(void *), updateFlightEffects(DebugSteering *);

extern void advancePosition(int *), retreatPosition(int *), launchMissile(void *);
extern void updateFlightAngles(int *, int *), computeVelocity(int *);

void steerDebugFlight(DebugSteering *obj) {

    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int coord __asm__("$4");
    register DebugSteering *current __asm__("$2");
    register DebugSteering *plane __asm__("$4");
    register DebugSteering *check __asm__("$5");

    register DebugSteering *flight __asm__("$3"); /* FAKE(asm): keep the reloaded pointer in v1 */

    if (gFlightButtons & 0x8000) {
        obj->rollRate -= 8192;
    }
    if (gFlightButtons & 0x2000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        flight = obj;
        flight->rollRate += 8192;
    }
    if (gFlightButtons & 0x4000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        flight = obj;
        flight->pitchRate += 4096;
    }
    if (gFlightButtons & 0x1000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        flight = obj;
        flight->pitchRate -= 4096;
    }
    if (gFlightButtons & 0x10) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        advancePosition(&obj->x);
    }
    if (gFlightButtons & 0x40) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        retreatPosition(&obj->x);
    }
    if (gFlightButtons & 4) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        flight = obj;
        flight->yawRate -= 4096;
    }
    if (gFlightButtons & 8) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        flight = obj;
        flight->yawRate += 4096;
    }
    value = gFlightButtons;
    temp = 0x100000;
    if (value & 32) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        plane = obj;
        value = plane->rate;
        value += temp;
        plane->rate = value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        temp = 0xFF00000;
        if (value > temp) plane->rate = temp;
    }
    if (gFlightButtons & 2) {
        temp = 4;
        current = obj;
        current->timer = temp;
    }
    if (gPressedButtons & 1) launchMissile(obj);
    if (gPressedButtons & 0x100) toggleViewTarget(&obj);
    check = obj;
    updateFlightAngles(&check->pitch, &check->pitchRate);
    current = obj;
    current->savedPitch = current->pitch;
    current->savedYaw = current->yaw;
    current->savedRoll = current->roll;
    temp = current->rate;
    if (temp < 0) temp += 255;
    current->speed = temp >> 8;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    computeVelocity(&obj->x);
    check = obj;
    coord = check->x;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (value < temp) {
        value = -0x8000000;
        if (coord >= 0) {
            check->x = coord + value;
        } else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            current = obj;
            temp = current->x;
            current->x = temp + 0x8000000;
        }
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        check = obj;
    }
    coord = check->z;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (value < temp) {
        value = -0x8000000;
        if (coord >= 0) {
            check->z = coord + value;
        } else {
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            current = obj;
            temp = current->z;
            current->z = temp + 0x8000000;
        }
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    plane = obj;
    if (plane->timer) updateFlightEffects(plane);
}
