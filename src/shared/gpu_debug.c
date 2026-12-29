#include "gpu.h"

extern char gPageFormat[], gClutFormat[];

void DumpTPage(u16 page) {
    if (GetGraphType()) {
        gGpuPrintf(gPageFormat, (page >> 9) & 3, (page >> 7) & 3,
                   (page << 6) & 0x7C0, (page << 3) & 0x300);
    } else {
        gGpuPrintf(gPageFormat, (page >> 7) & 3, (page >> 5) & 3,
                   (page << 6) & 0x7C0, (page << 4) & 0x100);
    }
}

void DumpClut(u16 clut) {
    gGpuPrintf(gClutFormat, (clut & 63) << 4, clut >> 6);
}
