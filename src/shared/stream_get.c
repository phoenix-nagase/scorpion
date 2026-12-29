#include "stream.h"

int getStreamFrame(u32 **data, RingEntry **header) {
    RingEntry *entry = &gStreamRing[gStreamReadIndex];

    if (STREAM_STATUS(entry) == 1) {
        gStreamReadIndex = 0;
        STREAM_STATUS(entry) = 0;
        entry = &gStreamRing[gStreamReadIndex];
    }
    if (STREAM_STATUS(entry) == 2) {
        STREAM_STATUS(entry) = 4;
        *data = (u32 *)(gStreamRing + gStreamCount) + gStreamReadIndex * 504;
        *header = entry;
        return 0;
    }
    return 1;
}
