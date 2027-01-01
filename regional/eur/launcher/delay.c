#include "launcher.h"

int drawDelay(void) {
    AddPrim(gOrderingCursor, &gTiles[gBufferIndex]);
    AddPrim(gOrderingCursor, &gDrawModes[gBufferIndex]);
    if (--gDelay) {
        __asm__ volatile("");
        return 0;
    } else {
        gDelay = 32;
        return 1;
    }
}
