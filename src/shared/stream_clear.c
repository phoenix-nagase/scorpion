#include "stream.h"

void clearStreamEntries(int index, u32 count) {
    int i;

    for (i = 0; i < count; i++) {
        __asm__(""); /* FAKE(asm): keep the loop branch delay slot empty */
        STREAM_CONTROL(&gStreamRing[i + index]) = 0;
    }
}
