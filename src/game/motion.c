#include "types.h"

typedef struct {
    s32 x, y, z;
    u8 pad0C[0x28];
    s32 dx, dy, dz;
    u8 pad40[0x104];
    s32 throttleInput;
    s32 brakeInput;
    u8 pad14C[0x4];
    s32 rollInput;
    u8 pad154[0x4];
    s32 pitchInput;
    u8 pad15C[0x4];
    s32 yawInput;
} Motion;

extern s32 gMotionYLimit;

int advancePosition(Motion *m) {
    s32 y = m->y + m->dy;
    s32 limit = gMotionYLimit;

    m->y = y;
    if (y > limit) {
        m->y = limit;
    }
    m->x += m->dx;
    m->z += m->dz;
    return 0;
}

int retreatPosition(Motion *m) {
    s32 y = m->y - m->dy;
    s32 limit = gMotionYLimit;

    m->y = y;
    if (y > limit) {
        m->y = limit;
    }
    m->x -= m->dx;
    m->z -= m->dz;
    return 0;
}

int setPitchInputMin(Motion *m) {
    m->pitchInput = 0;
    return 1;
}

int setPitchInputMax(Motion *m) {
    m->pitchInput = 255;
    return 1;
}

int setRollInputMin(Motion *m) {
    m->rollInput = 0;
    return 1;
}

int setRollInputMax(Motion *m) {
    m->rollInput = 255;
    return 1;
}

int setYawInputMin(Motion *m) {
    m->yawInput = 0;
    return 1;
}

int setYawInputMax(Motion *m) {
    m->yawInput = 255;
    return 1;
}

int applyDigitalThrottle(Motion *m) {
    m->throttleInput = 192;
    return 0;
}

int applyDigitalBrake(Motion *m) {
    m->brakeInput = 192;
    return 0;
}
