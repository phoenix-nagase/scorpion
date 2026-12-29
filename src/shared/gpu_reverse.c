#include "gpu.h"

extern int gGpuReverse;
extern char gReverseFormat[];

int SetGraphReverse(int mode) {
    int old = gGpuReverse;
    u32 value;

    if (gGpuDebug >= 2) {
        gGpuPrintf(gReverseFormat, mode);
    }
    gGpuReverse = mode;
    value = gGpuDriver->readRegister(8);
    value |= (gGpuReverse ? 0x08000080 : 0x08000000);
    gGpuDriver->writeControl(value);
    if (gGpuType == 2) {
        gGpuDriver->writeControl(gGpuReverse ? 0x20000501 : 0x20000504);
    }
    return old;
}

extern char gGraphDebugFormat[];

int SetGraphDebug(int level) {
    int old = gGpuDebug;
    gGpuDebug = level;
    if (level) {
        gGpuPrintf(gGraphDebugFormat, level, gGpuType, gGpuReverse);
    }
    return old;
}
