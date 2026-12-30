#include "gs_display.h"

u16 gGsBufferIndex;
extern u16 gGsBufferX[], gGsBufferY[];
void PutDrawEnv(void *);

void gsSetViewClip(s16 *clip) {
    int y = clip[1];
    register int x __asm__("$5") = clip[0]; /* FAKE(asm): keep X in a1 */
    y += gGsBufferY[gGsBufferIndex];
    x += gGsBufferX[gGsBufferIndex];
    gGsDrawEnv.clip[0] = x;
    gGsDrawEnv.clip[1] = y;
    {
        register int w __asm__("$5") = clip[2]; /* FAKE(asm): reuse the coordinate register */
        register int h __asm__("$6") = clip[3]; /* FAKE(asm): reuse the coordinate register */
        gGsDrawEnv.clip[2] = w;
        gGsDrawEnv.clip[3] = h;
    }
    PutDrawEnv(&gGsDrawEnv);
}
