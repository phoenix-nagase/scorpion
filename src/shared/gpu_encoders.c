#include "gpu.h"
u32 encodeDrawMode(int dfe, int dtd, u16 page) {
    if (gGpuType)
        return 0xE1000000 | (dtd ? 0x800 : 0) | (dfe ? 0x1000 : 0) | (page & 0x27FF);
    return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (page & 0x1FF);
}

u32 encodeAreaStart(s16 x, s16 y) {
    x = x < 0 ? 0 : x > 1023 ? 1023 : x;
    y = y < 0 ? 0 : y > (gGpuType ? 1023 : 511) ? (gGpuType ? 1023 : 511) : y;
    if (gGpuType)
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

u32 encodeAreaEnd(s16 x, s16 y) {
    x = x < 0 ? 0 : x > 1023 ? 1023 : x;
    y = y < 0 ? 0 : y > (gGpuType ? 1023 : 511) ? (gGpuType ? 1023 : 511) : y;
    if (gGpuType)
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE4000000 | ((y & 0x1FF) << 10) | (x & 0x3FF);
}

u32 encodeOffset(s16 x, s16 y) {
    if (gGpuType)
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

u32 encodeTextureWindow(GpuRect *window) {
    int fields[4];
    if (window) {
        fields[0] = (window->x & 255) >> 3;
        fields[2] = (-window->w & 255) >> 3;
        fields[1] = (window->y & 255) >> 3;
        fields[3] = (-window->h & 255) >> 3;
        return 0xE2000000 | (fields[1] << 15) | (fields[0] << 10) | (fields[3] << 5) | fields[2];
    }
    return 0;
}
