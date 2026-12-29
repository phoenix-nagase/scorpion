#include "request.h"

int cdFetchSector(void *, int);

void receiveCdSector(int status, u8 *result) {
    if (status == 1) {
        if (gCdRequest.remaining > 0) {
            cdFetchSector(gCdRequest.cursor, gCdRequest.words);
            gCdRequest.cursor += gCdRequest.words;
            gCdRequest.remaining--;
        }
    } else {
        gCdRequest.remaining = -1;
    }
    if (!gCdRequest.remaining) {
        if (gCdDataCallback)
            gCdDataCallback(5, result);
        cdSendCommand(9, 0, 0, 0);
        gCdSyncCallback = gCdRequest.sync;
        gCdReadyCallback = gCdRequest.ready;
    } else if (gCdRequest.remaining < 0) {
        retryCdRead();
    }
}
