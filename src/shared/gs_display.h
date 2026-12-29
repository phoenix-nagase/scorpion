#include "types.h"

typedef struct {
    s16 clip[4], offset[2], window[4], page;
    u8 dither, display, background;
} GsDrawEnv;

typedef struct {
    s16 x, y, w, h, screen[4];
    u8 interlace, rgb24;
} GsDispEnv;

extern GsDrawEnv gGsDrawEnv;
extern GsDispEnv gGsDisplayEnv;
extern u16 gGsBufferIndex, gGsUseDrawOffset;
