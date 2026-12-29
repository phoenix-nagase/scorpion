#include "effect.h"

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

    for (i = 0; i < 16; i++) {
        if (!gSmallObjects[i].state) {
            break;
        }
    }
    if (i < 16) {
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

    for (i = 0; i < 64; i++) {
        if (gEffects[i].active == 0) {
            break;
        }
    }
    if (i < 64) {
        slot = &gEffects[i];
        gEffects[i].field2C = 0;
        slot->frame = 0;
        gEffects[i].step = 0;
        gEffects[i].scaleX = slot->scaleY = 0x1000;
        result = i;
    } else {
        result = -1;
    }
    return result;
}
