#include "launcher.h"

u8 *unpack(u8 *src, u8 *dst) {
    int bits = *src++;
    int mask = (1 << bits) - 1;
    int limit = 1 << (16 - bits);
    u8 flags;
    int literal, word, count, offset, i;
    u8 *match;

    while ((flags = *src++) != 0) {
        for (;;) {
            literal = flags & 1;
            flags >>= 1;
            if (!flags)
                break;
            if (literal) {
                *dst++ = *src++;
            } else {
                int high = *src++;
                word = *src++ | (high << 8);
                offset = word & mask;
                if (!offset)
                    offset = mask + 1;
                match = dst - offset;
                count = word >> bits;
                if (!count)
                    count = limit;
                for (i = 0; i < count; ++i)
                    *dst++ = *match++;
            }
        }
    }
    return dst;
}
