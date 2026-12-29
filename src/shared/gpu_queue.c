#include "gpu.h"

extern char gQueueFormat[];

int SetGraphQueue(int mode) {
    int old = gGpuQueue;

    if (gGpuDebug >= 2) {
        gGpuPrintf(gQueueFormat, mode);
    }
    if (mode != gGpuQueue) {
        gGpuDriver->reset(1);
        gGpuQueue = mode;
    }
    return old;
}
