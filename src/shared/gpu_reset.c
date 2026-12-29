#include "gpu.h"

extern GpuDrawEnv gCurrentDrawEnv;
extern int gGpuReverse;
extern char gResetGraphFormat[];
void ResetCallback(void);
void biosGpuCommand49(u32);
void gpuFillBytes(void *, int, int); /* PROTO: pass -1 as a full word for the fill byte */

int ResetGraph(int mode) {
    u32 value;
    if (gGpuDebug >= 2)
        gGpuPrintf(gResetGraphFormat, mode);
    switch (mode & 3) {
    case 0:
        ResetCallback();
        gGpuType = gGpuDriver->reset(0);
        biosGpuCommand49((u32)gGpuDriver & 0xFFFFFF);
        break;
    case 1:
    case 2:
    case 3:
        gGpuType = gGpuDriver->reset(1);
        break;
    default:
        return -1;
    }
    gpuFillBytes(&gCurrentDrawEnv, -1, 92);
    gpuFillBytes(&gCurrentDisplayEnv, -1, 20);
    if (gGpuType) {
        value = gGpuDriver->readRegister(8);
        value |= (gGpuReverse ? 0x08000080 : 0x08000000);
        gGpuDriver->writeControl(value);
        if (mode & 8) {
            gGpuType = 2;
            gGpuDriver->writeControl(gGpuReverse ? 0x20000501 : 0x20000504);
        }
    }
    /* Only the invalid-mode path specifies a return value. */
}
