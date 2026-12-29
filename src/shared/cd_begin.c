#include "request.h"

/* ALIAS: address the remaining count directly in the common return path. */
extern volatile int gCdReadRemaining __asm__("gCdRequest+24");

int beginCdRead(void) {
    u8 result[8], param[8];
    register int error __asm__("$2"); /* FAKE(asm): use the return register for the error code */
    int sectors, time;
    startTimeout();
    while (cdWaitData(1, result)) {
        if (timedOut()) {
            gCdRequest.remaining = -1;
            return gCdRequest.remaining;
        }
    }
    gCdSyncCallback = 0;
    gCdReadyCallback = (DiscCallback)receiveCdSector;
    *gDriveIndex = 0;
    *gDrivePort3 = 0;
    param[0] = gCdRequest.mode;
    if (cdSendCommand(14, param, 0, 0))
        goto fail; /* FAKE(goto): both commands share the failure store */
    gCdRequest.cursor = gCdRequest.destination;
    gCdRequest.remaining = gCdRequest.sectors;
    if (cdSendCommand(6, 0, result, 0))
        goto fail;
    time = VSync(-1);
    sectors = gCdRequest.sectors + 480;
    __asm__("" : "=r"(sectors) : "0"(sectors)); /* FAKE(asm): add the timeout to the sector count first */
    gCdRequest.deadline = time + sectors;
    goto done;
fail:
    error = -1;
    __asm__("" : "=r"(error) : "0"(error)); /* FAKE(asm): issue the load in both branch delay slots */
    gCdReadRemaining = error;
done:
    return gCdReadRemaining;
}
