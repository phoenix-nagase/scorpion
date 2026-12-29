#include "gpu.h"

typedef struct {
    GpuRect clip;
    s16 offsetX, offsetY;
    GpuRect textureWindow;
    u16 page;
    u8 dither, drawToDisplay;
} GpuDrawEnv;

extern char gPageFormat[], gClipFormat[], gOffsetFormat[], gWindowFormat[], gDitherFormat[], gDrawDisplayFormat[];
extern char gDisplayFormat[], gScreenFormat[], gInterlaceFormat[], gRgbFormat[];

void DumpDrawEnv(GpuDrawEnv *env) {
    gGpuPrintf(gClipFormat, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    gGpuPrintf(gOffsetFormat, env->offsetX, env->offsetY);
    gGpuPrintf(gWindowFormat, env->textureWindow.x, env->textureWindow.y,
               env->textureWindow.w, env->textureWindow.h);
    gGpuPrintf(gDitherFormat, env->dither);
    gGpuPrintf(gDrawDisplayFormat, env->drawToDisplay);
    if (GetGraphType()) {
        gGpuPrintf(gPageFormat, (env->page >> 9) & 3, (env->page >> 7) & 3,
                   (env->page << 6) & 0x7C0, (env->page << 3) & 0x300);
    } else {
        gGpuPrintf(gPageFormat, (env->page >> 7) & 3, (env->page >> 5) & 3,
                   (env->page << 6) & 0x7C0, (env->page << 4) & 0x100);
    }
}

void DumpDispEnv(GpuDisplayEnv *env) {
    gGpuPrintf(gDisplayFormat, env->display.x, env->display.y, env->display.w, env->display.h);
    gGpuPrintf(gScreenFormat, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    gGpuPrintf(gInterlaceFormat, env->interlace);
    gGpuPrintf(gRgbFormat, env->rgb24);
}
