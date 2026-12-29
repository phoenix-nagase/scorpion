#include "types.h"

typedef struct {
    s32 x, y, z;
    u8 pad0C[0x28];
    s32 dx, dy, dz;
    u8 pad40[0x104];
    s32 field144;
    s32 field148;
    u8 pad14C[0x4];
    s32 field150;
    u8 pad154[0x4];
    s32 field158;
    u8 pad15C[0x4];
    s32 field160;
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

int func_80031DB8(Motion *m) {
    m->field158 = 0;
    return 1;
}

int func_80031DC4(Motion *m) {
    m->field158 = 255;
    return 1;
}

int func_80031DD4(Motion *m) {
    m->field150 = 0;
    return 1;
}

int func_80031DE0(Motion *m) {
    m->field150 = 255;
    return 1;
}

int func_80031DF0(Motion *m) {
    m->field160 = 0;
    return 1;
}

int func_80031DFC(Motion *m) {
    m->field160 = 255;
    return 1;
}

int func_80031E0C(Motion *m) {
    m->field144 = 192;
    return 0;
}

int func_80031E1C(Motion *m) {
    m->field148 = 192;
    return 0;
}
