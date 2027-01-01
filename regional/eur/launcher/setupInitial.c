#include "launcher.h"

void SetGeomOffset(int, int);

void setupInitial(void) {
    int i;
    SetGeomOffset(0, 0);
    for (i = 0; i < 2; ++i) {
        SetDefDrawEnv(&gBuffers[i], 0, 0, 640, 480);
        SetDefDispEnv(&gBuffers[i].display, 0, 0, 640, 480);
        gBuffers[i].page = 10;
        gBuffers[i].display.screenX = 6;
        gBuffers[i].display.screenY = 27;
        gBuffers[i].display.screenH = 240;
        gBuffers[i].display.interlaced = 1;
    }
    gFrameCount = 0;
}
