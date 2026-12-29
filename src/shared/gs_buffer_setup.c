#include "types.h"

extern s16 gGsBufferX[2], gGsBufferY[2], gGsClipBaseX[2], gGsClipBaseY[2];
extern u16 gGsUseDrawOffset;
void gsUpdateDrawEnv(void);
void gsUpdateDrawOffset(void);

void gsDefineBuffers(s16 x0, s16 y0, s16 x1, s16 y1) {
    gGsBufferX[0] = x0;
    gGsBufferX[1] = x1;
    gGsBufferY[0] = y0;
    gGsBufferY[1] = y1;
    if (gGsUseDrawOffset) {
        gGsClipBaseX[0] = 0;
        gGsClipBaseX[1] = 0;
        gGsClipBaseY[0] = 0;
        gGsClipBaseY[1] = 0;
    } else {
        gGsClipBaseX[0] = x0;
        gGsClipBaseX[1] = x1;
        gGsClipBaseY[0] = y0;
        gGsClipBaseY[1] = y1;
    }
    gsUpdateDrawEnv();
    gsUpdateDrawOffset();
}
