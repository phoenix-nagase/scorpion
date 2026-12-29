#include "gpu.h"

typedef struct {
    u32 mode;
    GpuRect *pixelRect;
    u32 *pixels;
    GpuRect *clutRect;
    u32 *clut;
} LoaderTim;

int OpenTIM(u32 *);
int ReadTIM(LoaderTim *);
int bootPrintf(const char *, ...);
extern char gLoaderOpenTimError[], gLoaderReadTimError[];

void loadLoaderImages(u32 **data, u16 count) {
    LoaderTim tim;
    u16 i;

    for (i = 0; i < count; i++, data++) {
        if (OpenTIM(*data) == -1)
            bootPrintf(gLoaderOpenTimError);
        if (ReadTIM(&tim) == -1)
            bootPrintf(gLoaderReadTimError);
        if (tim.clut)
            LoadImage(tim.clutRect, tim.clut);
        if (tim.pixels)
            LoadImage(tim.pixelRect, tim.pixels);
    }
}

void placeLoaderImage(u32 **data, int cx, int cy, int x, u16 y) {
    LoaderTim tim;
    GpuRect rect;

    if (OpenTIM(*data) == -1)
        bootPrintf(gLoaderOpenTimError);
    if (ReadTIM(&tim) == -1)
        bootPrintf(gLoaderReadTimError);
    if (tim.clut) {
        /* FAKE(asm): keep the source outside the rectangle copy registers. */
        register GpuRect *src __asm__("$6") = tim.clutRect;
        __asm__("" : : "r"(src));
        rect = *src;
        rect.x = cx;
        rect.y = cy;
        tim.clutRect = &rect;
        LoadImage(tim.clutRect, tim.clut);
    }
    if (tim.pixels) {
        /* FAKE(asm): retain the same copy registers for pixels. */
        register GpuRect *src __asm__("$6") = tim.pixelRect;
        __asm__("" : : "r"(src));
        rect = *src;
        rect.x = x;
        rect.y = y;
        tim.pixelRect = &rect;
        LoadImage(tim.pixelRect, tim.pixels);
    }
}
