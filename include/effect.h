#ifndef EFFECT_H
#define EFFECT_H

#include "types.h"

typedef struct {
    u8 pad00[0x28];
    int frame, field2C, active;
    u8 pad34[0xC];
    int firstFrame, field44;
    int flags;
    u8 pad4C[0x10];
    u8 r, g, b;
    u8 pad5F[9];
    int field68;
    int x, y, z, pad78, dx, dy, dz, pad88;
    u8 step, pad8D[3];
    int timer, field94, scaleX, scaleY, fieldA0;
} Effect;

#endif
