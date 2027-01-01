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
    return beginCdRead() > 0 ? 0 : -1;
}

extern u8 gDriveReadyResult[];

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
    } while (!mode && gCdRequest.remaining > 0);
    return gCdRequest.remaining;
}
