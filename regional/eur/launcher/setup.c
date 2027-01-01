#include "launcher.h"

int setupBuffers(void) {
    int i;

    SetDefDrawEnv(&gBuffers[0], 0, 0, 640, 240);
    SetDefDrawEnv(&gBuffers[1], 0, 240, 640, 240);
    SetDefDispEnv(&gBuffers[1].display, 0, 0, 640, 240);
    SetDefDispEnv(&gBuffers[0].display, 0, 240, 640, 240);
    for (i = 0; i < 2; i++) {
        gBuffers[i].display.interlaced = 0;
        gBuffers[i].display.screenX = 0;
        gBuffers[i].display.screenY = 30;
        gBuffers[i].display.screenH = 240;
    }
    SetDispMask(1);
    return 1;
}
