#include "gs_display.h"

u16 gGsBufferIndex, gGsUseDrawOffset;
extern u16 gGsBufferX[], gGsBufferY[];
s16 gGsCenter;
extern s16 gGsClipX, gGsClipY, gGsClipWidth, gGsClipHeight, gGsCenterY;
s16 gGsOffsetX, gGsOffsetY;
void gsUpdateDrawEnv(void);
void gsUpdateDrawOffset(void);
void gsSetGeometryOffset(int, int);
void PutDrawEnv(void *);
void PutDispEnv(void *);
void SetDispMask(int);

void gsUpdateDrawOffset(void) {
    int index = !gGsBufferIndex;
    int y = gGsCenterY + gGsBufferY[index];
    int x = gGsCenter + gGsBufferX[index];

    if (gGsUseDrawOffset) {
        gGsDrawEnv.offset[0] = x;
        gGsDrawEnv.offset[1] = y;
        gGsOffsetX = gGsOffsetY = 0;
    } else {
        gsSetGeometryOffset(x, y);
        gGsOffsetX = x;
        gGsOffsetY = y;
    }
}
