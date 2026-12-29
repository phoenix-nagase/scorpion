#include "types.h"

typedef struct {
    int active;
    int x;
    int y;
    int z;
    int field10;
    int id;
} SoundSlot;

extern SoundSlot gSoundSlots[16];

void resetSoundSlots(void) {
    int i;

    for (i = 0; i < 16; i++) {
        gSoundSlots[i].active = gSoundSlots[i].x = gSoundSlots[i].y =
            gSoundSlots[i].z = gSoundSlots[i].id = 0;
    }
}

int queuePositionedSound(int *position, int id) {
    int i, result, z;

    for (i = 0; i < 16; i++) {
        if (!gSoundSlots[i].active) {
            break;
        }
    }
    if (i < 16) {
        gSoundSlots[i].active = 1;
        gSoundSlots[i].x = position[0];
        gSoundSlots[i].y = position[1];
        z = position[2];
        gSoundSlots[i].id = id;
        gSoundSlots[i].z = z;
        result = 0;
    } else {
        result = 1;
    }
    return result;
}
