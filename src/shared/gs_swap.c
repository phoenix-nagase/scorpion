#include "gs_display.h"

u16 gGsBufferIndex;
extern s16 gGsBufferX[], gGsBufferY[];
extern s16 gGsClipX, gGsClipY, gGsClipWidth, gGsClipHeight, gGsCenter, gGsCenterY;
extern s16 gGsOffsetX, gGsOffsetY;
void gsUpdateDrawEnv(void);
void gsUpdateDrawOffset(void);
void gsSetGeometryOffset(int, int);
void PutDrawEnv(void *);
void PutDispEnv(void *);
void SetDispMask(int);

extern s16 gGsNodeStack[][20];

void gsSwapBuffers(void) {
    int i;

    gGsDisplayEnv.x = gGsBufferX[gGsBufferIndex];
    gGsDisplayEnv.y = gGsBufferY[gGsBufferIndex];
    PutDispEnv(&gGsDisplayEnv);
    SetDispMask(1);
    if (gGsBufferIndex == 0)
        gGsBufferIndex = 1;
    else
        gGsBufferIndex = 0;
    gsUpdateDrawEnv();
    gsUpdateDrawOffset();
    for (i = 0; i < 32; i++)
        gGsNodeStack[i][0] = 0;
}
