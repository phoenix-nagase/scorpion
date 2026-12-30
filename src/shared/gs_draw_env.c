#include "gs_display.h"

u16 gGsBufferIndex;
extern u16 gGsBufferX[], gGsBufferY[];
void PutDrawEnv(void *);

s16 gGsClipX;
extern s16 gGsClipY, gGsClipWidth, gGsClipHeight;

void gsUpdateDrawEnv(void) {
    register int x __asm__("$4") = gGsClipX; /* FAKE(asm): retain the X origin until the first addition */
    register int dx __asm__("$3") = gGsBufferX[gGsBufferIndex]; /* FAKE(asm): share v1 for both offsets */
    register int horizontal __asm__("$5") = x + dx; /* FAKE(asm): reuse a1 for width */
    int dy = gGsBufferY[gGsBufferIndex];
    register int vertical __asm__("$2"); /* FAKE(asm): reuse v0 for height */

    gGsDrawEnv.clip[0] = horizontal;
    __asm__("" ::: "memory"); /* FAKE(asm): keep the first clip write before the remaining reads */
    vertical = gGsClipY;
    horizontal = gGsClipWidth;
    vertical += dy;
    gGsDrawEnv.clip[1] = vertical;
    vertical = gGsClipHeight;
    gGsDrawEnv.clip[2] = horizontal;
    gGsDrawEnv.clip[3] = vertical;
    PutDrawEnv(&gGsDrawEnv);
}
