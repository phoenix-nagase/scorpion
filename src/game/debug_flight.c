#include "types.h"

typedef struct {
    u8 pad0[0x48];
    int x, y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xC4];
    int timer, rate;
} DebugFlight;
extern int gFlightButtons, gPressedButtons;
extern void toggleViewTarget(void *), updateFlightEffects(DebugFlight *);

void moveDebugFlight(DebugFlight *obj) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int coord __asm__("$4");
    register DebugFlight *current __asm__("$2");
    register DebugFlight *plane __asm__("$4");
    register DebugFlight *check __asm__("$5");

    if (gFlightButtons & 0x8000) {
        obj->x -= obj->speed;
    }
    if (gFlightButtons & 0x2000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        current = obj;
        temp = current->x;
        coord = current->speed;
        current->x = temp + coord;
    }
    if (gFlightButtons & 0x4000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        current = obj;
        temp = current->z;
        coord = current->speed;
        current->z = temp - coord;
    }
    if (gFlightButtons & 0x1000) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        current = obj;
        temp = current->z;
        coord = current->speed;
        current->z = temp + coord;
    }
    if (gFlightButtons & 0x10) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        current = obj;
        temp = current->y;
        coord = current->speed;
        current->y = temp + coord;
    }
    if (gFlightButtons & 0x40) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        current = obj;
        temp = current->y;
        coord = current->speed;
        current->y = temp - coord;
    }
    value = gFlightButtons;
    temp = 0x100000;
    if (value & 4) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        plane = obj;
        value = plane->rate;
        value += temp;
        plane->rate = value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        temp = 0xFF00000;
        if (value > temp) plane->rate = temp;
    }
    value = gFlightButtons;
    temp = -0x100000;
    if (value & 8) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        plane = obj;
        value = plane->rate;
        value += temp;
        plane->rate = value;
        if (value < 0) plane->rate = 0;
    }
    if (gPressedButtons & 0x100) toggleViewTarget(&obj);
    current = obj;
    current->pitch = 0x10E001;
    temp = current->rate;
    current->yaw = current->roll = 0;
    if (temp < 0) temp += 255;
    current->speed = temp >> 8;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    check = obj;
    coord = check->x;
    value = 0x7F000000;
    temp = coord;
    if (coord < 0) temp = -temp;
    if (value < temp) {
        value = -0x1000000;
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
        value = -0x1000000;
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
