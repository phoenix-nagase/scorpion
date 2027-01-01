#include "drive.h"

extern volatile u8 *gDriveIndex, *gDrivePort3;
extern volatile u32 *gCdDelay, *gCdCommonDelay, *gCdDmaPriority, *gCdDmaAddress, *gCdDmaBlock, *gCdDmaControl;

int cdFetchSector(void *destination, int words) {
    startTimeout();
    while (*gCdDmaControl & 0x1000000) {
        if (timedOut()) return -1;
    }
    *gDriveIndex = 0;
    *gDrivePort3 = 0x80;
    *gCdDelay = 0x20943;
    *gCdCommonDelay = 0x132C;
    *gCdDmaPriority |= 0x8000;
    *gCdDmaControl = 0;
    *gCdDmaAddress = (u32)destination;
    *gCdDmaBlock = words | 0x10000;
    *gCdDmaControl = 0x11000000;
    return 0;
}
