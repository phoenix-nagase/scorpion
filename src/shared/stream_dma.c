#include "stream.h"

void cdStreamDma(void) {
    STREAM_STATUS(&gStreamRing[gStreamWriteIndex]) = 2;
    gStreamBusy = 0;
    gStreamWriteIndex = gStreamNextIndex;
    if (gStreamCallback) {
        gStreamCallback();
    }
    *gCdIndexPort = 0;
    *gCdRequestPort = 0x80;
}
