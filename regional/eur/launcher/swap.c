#include "launcher.h"

void swapBuffers(void) {
    gBufferIndex = !gBufferIndex;
    gActiveBuffer = &gBuffers[gBufferIndex];
    if (!gBufferIndex)
        gOrderingCursor = gOrderingTables[0][0];
    else
        gOrderingCursor = gOrderingTables[1][0];
    ClearOTagR(gOrderingCursor, 2);
}
