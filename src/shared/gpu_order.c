#include "gpu.h"

extern char gClearTableFormat[], gDrawTableFormat[];

u32 *ClearOTagR(u32 *table, int count) {
    if (gGpuDebug >= 2) {
        gGpuPrintf(gClearTableFormat, table, count);
    }
    gGpuDriver->clearReverse(table, count);
    return table;
}

void DrawPrim(u32 *packet) {
    int size = ((u8 *)packet)[3];
    gGpuDriver->sync(0);
    gGpuDriver->send(packet + 1, size);
}

void DrawOTag(u32 *table) {
    if (gGpuDebug >= 2) {
        gGpuPrintf(gDrawTableFormat, table);
    }
    gGpuDriver->submit(gGpuDriver->draw, table, 0);
}
