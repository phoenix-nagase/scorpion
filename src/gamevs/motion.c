#include "types.h"

typedef struct {
    s32 x, y, z;
    u8 pad0C[0x28];
    s32 dx, dy, dz;
    u8 pad40[0x114];
    s32 throttleInput;
    s32 brakeInput;
    u8 pad15C[0x4];
    s32 rollInput;
    u8 pad164[0x4];
    s32 pitchInput;
    u8 pad16C[0x4];
    s32 yawInput;
} VersusMotion;

extern s32 gMotionYLimit;

int advancePosition(VersusMotion *m) {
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

int retreatPosition(VersusMotion *m) {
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

int setPitchInputMin(VersusMotion *m) {
    m->pitchInput = 0;
    return 1;
}

int setPitchInputMax(VersusMotion *m) {
    m->pitchInput = 255;
    return 1;
}

int setRollInputMin(VersusMotion *m) {
    m->rollInput = 0;
    return 1;
}

int setRollInputMax(VersusMotion *m) {
    m->rollInput = 255;
    return 1;
}

int setYawInputMin(VersusMotion *m) {
    m->yawInput = 0;
    return 1;
}

int setYawInputMax(VersusMotion *m) {
    m->yawInput = 255;
    return 1;
}

int applyDigitalThrottle(VersusMotion *m) {
    m->throttleInput = 192;
    return 0;
}

int applyDigitalBrake(VersusMotion *m) {
    m->brakeInput = 192;
    return 0;
}
