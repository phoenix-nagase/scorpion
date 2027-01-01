#include "gpu.h"

extern void DrawPrim(u32 *packet);
extern char gFillName[], gOtherName[], gFirstFormat[], gDepthFormat[];
extern char gDumpLabel[], gItemFormat[], gLastFormat[], gSizeFormat[];
extern char *gPrimNames[];
extern u8 gPrimSizes[];
extern int gpuInspectPrim(char *, u32 *);

#define LAST(p) ((*(p) & 0xffffff) == 0xffffff)
#define NEXT(p) ((u32 *)((*(p) & 0xffffff) | 0x80000000))
#define COUNT(p) (((u8 *)(p))[3])
#define CODE(p) (((u8 *)(p))[7])
static inline char *NAME(u8 c) {
    if (c == 2) return gFillName;
    if (c >= 32 && c < 128) return gPrimNames[(c - 32) / 4];
    return gOtherName;
}

static inline u8 SIZE(u8 c) {
    if (c == 2) return 3;
    if (c >= 32 && c < 128) return gPrimSizes[(c - 32) / 4];
    return 0;
}

void gpuInspectTable(u32 *table) {
    while (!LAST(table)) {
        if (COUNT(table)) DrawPrim(table);
        table = NEXT(table);
    }
    if (COUNT(table)) DrawPrim(table);
}

void gpuDumpTable(u32 *table) {
    int depth = 1;
    gGpuPrintf(gFirstFormat, 0);
    while (!LAST(table)) {
        if (!COUNT(table)) {
            if (COUNT(NEXT(table))) gGpuPrintf(gDepthFormat, depth);
            depth++;
        } else {
            gpuInspectPrim(gDumpLabel, table);
            gGpuPrintf(gItemFormat, NAME(CODE(table)));
        }
        table = NEXT(table);
    }
    gpuInspectPrim(gDumpLabel, table);
    gGpuPrintf(gLastFormat, NAME(CODE(table)));
}

int gpuInspectPrim(char *label, u32 *packet) {
    u8 code = CODE(packet);
    u8 expected = SIZE(code);
    if (expected && expected != COUNT(packet)) {
        gGpuPrintf(gSizeFormat, label, packet, NAME(CODE(packet)), COUNT(packet));
        return -1;
    }
    return 0;
}
