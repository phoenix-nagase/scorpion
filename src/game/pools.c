#include "effect.h"

typedef struct {
    u8 pad00[0x28];
    s32 field28;
    s32 field2C;
    s32 state;
    u8 pad34[0xD8];
    s32 field10C;
    u8 pad110[0x8C];
} Object;

extern Object gObjects[];

int findFreeObject(void) {
    int i, result;

    for (i = 0; i < 63; i++) {
        if (!gObjects[i].state) {
            break;
        }
    }
    if (i < 63) {
        gObjects[i].field28 = 0;
        gObjects[i].field10C = 0;
        result = i;
    } else {
        result = -1;
    }
    return result;
}

typedef struct {
    u8 pad00[0x28];
    s32 field28;
    s32 field2C;
    s32 state;
    u8 pad34[0xD8];
    u8 field10C;
    u8 pad10D[0x1B];
} SmallObject;

extern SmallObject gSmallObjects[];

int findFreeSmallObject(void) {
    int i, result;

    for (i = 0; i < 32; i++) {
        if (!gSmallObjects[i].state) {
            break;
        }
    }
    if (i < 32) {
        gSmallObjects[i].field28 = 0;
        gSmallObjects[i].field10C = 0;
        result = i;
    } else {
        result = -1;
    }
    return result;
}

extern Effect gEffects[];

int findFreeEffect(void) {
    int i, result;
    Effect *slot;

    for (i = 0; i < 96; i++) {
        if (gEffects[i].active == 0) {
            break;
        }
    }
    if (i < 96) {
        slot = &gEffects[i];
        gEffects[i].field2C = 0;
        slot->frame = 0;
        slot->field94 = 0;
        gEffects[i].step = 0;
        gEffects[i].scaleX = slot->scaleY = 0x1000;
        result = i;
    } else {
        result = -1;
    }
    return result;
}
