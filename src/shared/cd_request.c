#include "request.h"

int cdStartRead(u32 destination, int sectors, int mode) {
    gCdRequest.mode = mode;
    switch (gCdRequest.mode & 0x30) {
    case 0: gCdRequest.words = 512; break;
    case 32: gCdRequest.words = 585; break;
    default: gCdRequest.words = 582;
    }
    gCdRequest.destination = (u32 *)destination;
    gCdRequest.sectors = sectors;
    gCdRequest.retries = 16;
    gCdRequest.sync = gCdSyncCallback;
    gCdRequest.ready = gCdReadyCallback;
    if (beginCdRead() < 0)
        return retryCdRead() > 0 ? 0 : -1;
    return 0;
}

extern u8 gDriveReadyResult[];
int cdWaitDma(int);

int cdPoll(int mode, u8 *result) {
    do {
        u8 *dst = result, *src = gDriveReadyResult;
        int i = 8;
        if (dst)
            while (i--)
                *dst++ = *src++;
        if (VSync(-1) > gCdRequest.deadline)
            gCdRequest.remaining = -1;
        if (gCdRequest.remaining < 0)
            retryCdRead();
        if (!gCdRequest.remaining)
            cdWaitDma(0);
    } while (!mode && gCdRequest.remaining > 0);
    return gCdRequest.remaining;
}
