#include "versus.h"

extern int gPlayerModes[2];
extern int gTintCounter;

void setPlayerTint(VersusSprite *sprite) {
    int level;
    int phase;

    switch (gPlayerModes[sprite->packedId >> 4]) {
    case 2:
        level = 128;
        break;
    case 4:
        phase = gTintCounter & 7;
        if (gTintCounter & 8) {
            level = (phase ^ 7) << 3;
        } else {
            level = phase << 3;
        }
        level += 64;
        break;
    default:
        level = 64;
    }
    sprite->r = sprite->g = sprite->b = level;
}

void setSharedTint(VersusSprite *sprite) {
    int level;
    int phase;

    if (gPlayerModes[0] == 5 || gPlayerModes[1] == 5) {
        phase = gTintCounter & 7;
        if (gTintCounter & 8) {
            level = (phase ^ 7) << 3;
        } else {
            level = phase << 3;
        }
        level += 64;
    } else if (gPlayerModes[0] == 3 || gPlayerModes[1] == 3) {
        level = 128;
    } else {
        level = 64;
    }
    sprite->r = sprite->g = sprite->b = level;
}
