#include "gpu.h"

int LoadTPage(u32 *pixels, int depth, int blend, int x, int y, int w, int h) {
    GpuRect rect;

    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (depth) {
    case 0: rect.w = w / 4; break;
    case 1: rect.w = w / 2; break;
    case 2: rect.w = w; break;
    }
    LoadImage(&rect, pixels);
    return GetTPage(depth, blend, x, y);
}

int LoadClut(u32 *colors, int x, int y) {
    GpuRect rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, colors);
    return GetClut(x, y);
}
