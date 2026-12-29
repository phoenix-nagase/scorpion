#include "gpu.h"

extern volatile u32 *gGpuControlPort, *gOtcAddress, *gOtcBlock, *gOtcControl, *gGpuDmaPriority;
void gpuStartTimeout(void);
int gpuCheckTimeout(void);

u32 gpuReadStatus(void) {
    return *gGpuControlPort;
}

int gpuClearReverse(u32 *table, int count) {
    *gGpuDmaPriority |= 0x08000000;
    *gOtcControl = 0;
    *gOtcAddress = (u32)&table[count - 1];
    *gOtcBlock = count;
    *gOtcControl = 0x11000002;
    gpuStartTimeout();
    while (*gOtcControl & 0x01000000) {
        if (gpuCheckTimeout())
            return -1;
    }
    return count;
}
