#include "gpu.h"

typedef struct { u32 address : 24; u32 length : 8; } Tag;
extern char gForwardTableFormat[];
u32 *ClearOTag(u32 *table, int count) {
    if (gGpuDebug >= 2) {
        gGpuPrintf(gForwardTableFormat, table, count);
    }
    while (--count) {
        ((u8 *)table)[3] = 0;
        ((Tag *)table)->address = (u32)(table + 1);
        table++;
    }
    *table = 0xFFFFFF;
    return table;
}
