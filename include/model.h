#ifndef MODEL_H
#define MODEL_H

#include "gpu.h"

typedef struct {
    u32 mode;
    GpuRect *palette;
    u32 *colors;
    GpuRect *rect;
    u32 *pixels;
} TimImage;

int readTimHeader(u32 *, TimImage *);
int readTmdObject(u32 *, int, void **, void **, void **);

#endif
