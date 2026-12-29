#include "types.h"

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

typedef struct {
    u8 pad00[0x28];
    int field28;
    int field2C;
    int type;
    u8 pad34[0x38];
    int x, y, z;
    u8 pad78[0x14];
    u8 field8C;
    u8 pad8D[7];
    int field94;
    int scaleX;
    int scaleY;
    int fieldA0;
} Effect;

extern Effect gEffects[];

int findFreeEffect(void) {
    int i, result;
    Effect *slot;

    for (i = 0; i < 64; i++) {
        if (gEffects[i].type == 0) {
            break;
        }
    }
    if (i < 64) {
        slot = &gEffects[i];
        gEffects[i].field2C = 0;
        slot->field28 = 0;
        gEffects[i].field8C = 0;
        gEffects[i].scaleX = slot->scaleY = 0x1000;
        result = i;
    } else {
        result = -1;
    }
    return result;
}
