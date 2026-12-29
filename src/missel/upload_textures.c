#include "gpu.h"

typedef struct { int mode; GpuRect *pixels; u32 *data; GpuRect *palette; u32 *clut; } SelectionTim;
extern char gSelectionOpenTimError[], gSelectionReadTimError[];
extern int OpenTIM(u8 *), ReadTIM(SelectionTim *);
extern int bootPrintf(const char *, ...);

void uploadSelectionTextures(u8 **images, u16 count) {
    SelectionTim tim;
    u16 i;
    for (i = 0; i < count; i++, images++) {
        if (OpenTIM(*images) == -1) bootPrintf(gSelectionOpenTimError);
        if (ReadTIM(&tim) == -1) bootPrintf(gSelectionReadTimError);
        if (tim.data) LoadImage(tim.pixels, tim.data);
        if (tim.clut) LoadImage(tim.palette, tim.clut);
    }
}
