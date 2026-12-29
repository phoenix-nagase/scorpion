#ifndef VERSUS_H
#define VERSUS_H

#include "types.h"

typedef struct {
    u8 pad00[0x38];
    s32 spriteIndex;
    u8 pad3C[4];
    s32 packedId;
    u8 pad44[0x18];
    u8 r, g, b;
} VersusSprite;

extern int gVersusSelections[2];

#endif
