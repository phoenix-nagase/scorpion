#include "types.h"

extern volatile int gVBlankCount;
extern volatile u32 *gVSyncStatus, *gVSyncTimer;
extern int gLastTimer;
extern volatile int gLastVBlank;
extern char gVSyncTimeoutMessage[];
void biosVSyncPrintf(char *);
void ChangeClearPAD(int);
void biosChangeClearCounter(int, int);
void waitForVBlank(int, int);

int VSync(int mode) {
    u32 status = *gVSyncStatus;
    int elapsed = (*gVSyncTimer - gLastTimer) & 0xFFFF;

    if (mode < 0)
        return gVBlankCount;
    if (mode == 1)
        return elapsed;
    waitForVBlank(mode > 0 ? gLastVBlank + (mode - 1) : gLastVBlank, mode > 0 ? mode - 1 : 0);
    status = *gVSyncStatus;
    waitForVBlank(gVBlankCount + 1, 1);
    if (status & 0x80000) {
        while (!((status ^ *gVSyncStatus) & 0x80000000)) {
        }
    }
    gLastVBlank = gVBlankCount;
    gLastTimer = *gVSyncTimer;
    return elapsed;
}

void waitForVBlank(int target, int frames) {
    volatile int limit = frames << 15;

    while (gVBlankCount < target) {
        if (--limit == -1) {
            biosVSyncPrintf(gVSyncTimeoutMessage);
            ChangeClearPAD(0);
            biosChangeClearCounter(3, 0);
            break;
        }
    }
}
