#include "types.h"

extern u32 gStreamLimit;

void copyStreamWords(u32 *dest, const u32 *src, u32 count) {
    u32 i;

    for (i = 0; i < count; i++) {
        *dest++ = *src++;
    }
}

int setStreamLimit(u32 limit) {
    int result;

    if (limit >= 32) {
        result = 1;
    } else {
        gStreamLimit = limit;
        result = 0;
    }

    return result;
}
