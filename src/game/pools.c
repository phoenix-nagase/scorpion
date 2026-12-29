#include "flight_object.h"

#include "effect.h"

int findFreeObject(void) {
    int i, result;

    for (i = 0; i < 63; i++) {
        if (!gObjects[i].active) {
            break;
        }
    }
    if (i < 63) {
        gObjects[i].frame = 0;
        gObjects[i].state = 0;
        result = i;
    } else {
        result = -1;
    }
    return result;
}

int findFreeSmallObject(void) {
    int i, result;

    for (i = 0; i < 32; i++) {
        if (!gSmallObjects[i].active) {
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
