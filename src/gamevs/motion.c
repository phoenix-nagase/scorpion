#include "types.h"

typedef struct {
    s32 x, y, z;
    u8 pad0C[0x28];
    s32 dx, dy, dz;
    u8 pad40[0x114];
    s32 field154;
    s32 field158;
    u8 pad15C[0x4];
    s32 field160;
    u8 pad164[0x4];
    s32 field168;
    u8 pad16C[0x4];
    s32 field170;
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

int func_8002E374(VersusMotion *m) {
    m->field168 = 0;
    return 1;
}

int func_8002E380(VersusMotion *m) {
    m->field168 = 255;
    return 1;
}

int func_8002E390(VersusMotion *m) {
    m->field160 = 0;
    return 1;
}

int func_8002E39C(VersusMotion *m) {
    m->field160 = 255;
    return 1;
}

int func_8002E3AC(VersusMotion *m) {
    m->field170 = 0;
    return 1;
}

int func_8002E3B8(VersusMotion *m) {
    m->field170 = 255;
    return 1;
}

int func_8002E3C8(VersusMotion *m) {
    m->field154 = 192;
    return 0;
}

int func_8002E3D8(VersusMotion *m) {
    m->field158 = 192;
    return 0;
}
