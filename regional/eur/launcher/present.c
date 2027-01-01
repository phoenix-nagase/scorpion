#include "launcher.h"

void present(void) {
    u32 unused[4];
    gBuffers[gBufferIndex].red = gBackdrop[0];
    gBuffers[gBufferIndex].green = gBackdrop[1];
    gBuffers[gBufferIndex].blue = gBackdrop[2];
    PutDispEnv(&gActiveBuffer->display);
    PutDrawEnv(gActiveBuffer);
    gFrameCount++;
}
