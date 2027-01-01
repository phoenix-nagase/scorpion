#include "launcher.h"

extern s16 gBlock;
extern unsigned gQuota;
extern int gStep, gBits, gMask, gLimit, gCount, gIndex;
extern u8 *gSource, *gOutput, *gMatch, gFlags;
u8 *unpack(u8 *, u8 *);

int unpackChunk(u8 *input, u8 *output, unsigned bytes) {
    unsigned quota;
    unsigned step;
    u8 *src, *dst;
    int bits, mask, limit;
    register int index __asm__("$13"), count __asm__("$12");
    register u8 *match __asm__("$11");
    u8 flags;
    unsigned written;
    int done, literal, word, offset;

    if (bytes == 0) {
        unpack(input, output);
        return 1;
    }
    quota = gQuota;
    step = gStep;
    src = gSource;
    dst = gOutput;
    bits = gBits;
    mask = gMask;
    limit = gLimit;
    match = gMatch;
    index = gIndex;
    flags = gFlags;
    count = gCount;
    if (gBlock == 0) {
        src = input;
        dst = output;
        quota = bytes;
        step = 0;
        bits = *src++;
        mask = (1 << bits) - 1;
        limit = 1 << (16 - bits);
    }
    written = 0;
    done = 0;
    while (written < quota && !done) {
        switch (step) {
        case 0:
            flags = *src++;
            if (!flags)
                done = 1;
            else
                step = 1;
            break;
        case 1:
            literal = flags & 1;
            flags >>= 1;
            if (!flags) {
                step = 0;
                break;
            }
            if (literal) {
                *dst++ = *src++;
                written++;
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
                index = 0;
                step = 2;
            }
            break;
        case 2:
            if (index < count) {
                index++;
                *dst++ = *match++;
                written++;
            } else
                step = 1;
            break;
        }
    }
    gQuota = quota;
    gStep = step;
    gSource = src;
    gOutput = dst;
    gBits = bits;
    gMask = mask;
    gLimit = limit;
    gMatch = match;
    gCount = count;
    gIndex = index;
    gFlags = flags;
    if (done) {
        gBlock = 0;
        return 1;
    } else {
        gBlock++;
        return 0;
    }
}
