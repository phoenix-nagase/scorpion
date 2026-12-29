#include "gpu.h"

extern char gBadRectFormat[], gRectFormat[], gRectNameFormat[], gClearName[];
extern char gLoadName[], gStoreName[], gMoveName[];
extern char gSyncCallbackFormat[], gMaskFormat[], gSyncFormat[];

int GetGraphType(void) {
    return gGpuType;
}

int GetGraphDebug(void) {
    return gGpuDebug;
}

DrawCallback DrawSyncCallback(DrawCallback callback) {
    DrawCallback previous;

    if (gGpuDebug >= 2) {
        gGpuPrintf(gSyncCallbackFormat, callback);
    }
    previous = gGpuCallback;
    gGpuCallback = callback;
    return previous;
}

void SetDispMask(int enabled) {
    if (gGpuDebug >= 2) {
        gGpuPrintf(gMaskFormat, enabled);
    }
    gGpuDriver->writeControl(enabled ? 0x03000000 : 0x03000001);
}

int DrawSync(int mode) {
    if (gGpuDebug >= 2) {
        gGpuPrintf(gSyncFormat, mode);
    }
    return gGpuDriver->sync(mode);
}

void checkImageRect(char *name, GpuRect *rect) {
    switch (gGpuDebug) {
    case 1:
        if (rect->w > 1024 || rect->w + rect->x > 1024 ||
            rect->y > 1024 || rect->y + rect->h > 1024 ||
            rect->w <= 0 || rect->x < 0 || rect->y < 0 || rect->h <= 0) {
            gGpuPrintf(gBadRectFormat, name);
            gGpuPrintf(gRectFormat, rect->x, rect->y, rect->w, rect->h);
        }
        break;
    case 2:
        gGpuPrintf(gRectNameFormat, name);
        gGpuPrintf(gRectFormat, rect->x, rect->y, rect->w, rect->h);
        break;
    }
}

int ClearImage(GpuRect *rect, u8 r, u8 g, u8 b) {
    checkImageRect(gClearName, rect);
    return gGpuDriver->enqueue(gGpuDriver->clear, rect, sizeof(*rect), (b << 16) | (g << 8) | r);
}

int LoadImage(GpuRect *rect, u32 *pixels) {
    checkImageRect(gLoadName, rect);
    return gGpuDriver->enqueue(gGpuDriver->load, rect, sizeof(*rect), (u32)pixels);
}

int StoreImage(GpuRect *rect, u32 *pixels) {
    checkImageRect(gStoreName, rect);
    return gGpuDriver->enqueue(gGpuDriver->store, rect, sizeof(*rect), (u32)pixels);
}

int MoveImage(GpuRect *rect, int x, int y) {
    u32 packet[5];

    checkImageRect(gMoveName, rect);
    packet[0] = 0x04FFFFFF;
    packet[1] = 0x80000000;
    packet[2] = ((u32 *)rect)[0];
    packet[3] = ((u32)y << 16) | (x & 0xFFFF);
    packet[4] = ((u32 *)rect)[1];
    return gGpuDriver->enqueue(gGpuDriver->draw, packet, sizeof(packet), 0);
}
