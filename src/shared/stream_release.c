#include "stream.h"

int releaseStreamFrame(u32 *data) {
    int index = (data - (u32 *)(gStreamRing + gStreamCount)) / 504;
    s16 chunks = gStreamRing[index].fields[3];
    int i;

    if (gStreamRing[index].fields[0] != 4) {
        return 1;
    }
    for (i = 0; i < chunks; i++) {
        STREAM_STATUS(&gStreamRing[i + index]) = 0;
    }
    gStreamReadIndex = i + index;
    return 0;
}
