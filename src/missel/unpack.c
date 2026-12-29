#include "types.h"

u8 *unpackSelection(u8 *src, u8 *dst) {
    int bits = *src++;
    int mask = (1 << bits) - 1;
    int maxRun = 1 << (16 - bits);
    u8 flags;
    int token, distance, n, i, literal;
    u8 *copy;
    while ((flags = *src++)) {
        for (;;) {
            literal = flags & 1;
            flags >>= 1;
            if (!flags) break;
            if (literal) *dst++ = *src++;
            else {
                register int high __asm__("$2") = *src++ << 8; /* FAKE(asm): hold the upper byte in v0 */
                token = *src++ | high;
                distance = token & mask;
                if (!distance) distance = mask + 1;
                copy = dst - distance;
                n = token >> bits;
                if (!n) n = maxRun;
                for (i = 0; i < n; i++) *dst++ = *copy++;
            }
        }
    }
    return dst;
}

short gSelectionChunkIndex;
unsigned gSelectionChunkLimit;
int gSelectionChunkState;
u8 *gSelectionChunkSrc, *gSelectionChunkDst;
int gSelectionChunkBits, gSelectionChunkMask, gSelectionChunkMax;
u8 *gSelectionChunkCopy;
int gSelectionChunkRun, gSelectionChunkCopied;
u8 gSelectionChunkFlags;

void resetSelectionStream(void) {
    gSelectionChunkIndex = 0;
}

int unpackSelectionChunk(u8 *input, u8 *output, unsigned limit) {
    unsigned budget, written;
    unsigned state; int bits, mask, maxRun;
    u8 *src, *dst;
    register u8 *copy __asm__("$11"); /* FAKE(asm): preserve the back-reference pointer */
    register int n __asm__("$12"); /* FAKE(asm): preserve run length */
    int i;
    u8 flags;
    int token, distance, literal, done;
    if (!limit) {
        unpackSelection(input, output);
        return 1;
    }
    budget = gSelectionChunkLimit;
    state = gSelectionChunkState;
    src = gSelectionChunkSrc;
    dst = gSelectionChunkDst;
    bits = gSelectionChunkBits;
    mask = gSelectionChunkMask;
    maxRun = gSelectionChunkMax;
    copy = gSelectionChunkCopy;
    i = gSelectionChunkCopied;
    flags = gSelectionChunkFlags;
    n = gSelectionChunkRun;
    if (!gSelectionChunkIndex) {
        src = input;
        dst = output;
        budget = limit;
        state = 0;
        bits = *src++;
        mask = (1 << bits) - 1;
        maxRun = 1 << (16 - bits);
    }
    written = 0;
    done = 0;
    while (written < budget && !done) {
        switch (state) {
        case 0:
            flags = *src++;
            if (!flags) done = 1;
            else state = 1;
            break;
        case 1:
            literal = flags & 1;
            flags >>= 1;
            if (!flags) state = 0;
            else if (literal) {
                *dst++ = *src++;
                written++;
            } else {
                register int high __asm__("$2") = *src++ << 8; /* FAKE(asm): hold the upper byte in v0 */
                token = *src++ | high;
                distance = token & mask;
                if (!distance) distance = mask + 1;
                copy = dst - distance;
                n = token >> bits;
                if (!n) n = maxRun;
                i = 0;
                state = 2;
            }
            break;
        case 2:
            if (i < n) {
                i++;
                *dst++ = *copy++;
                written++;
            } else state = 1;
            break;
        }
    }
    gSelectionChunkLimit = budget;
    gSelectionChunkState = state;
    gSelectionChunkSrc = src;
    gSelectionChunkDst = dst;
    gSelectionChunkBits = bits;
    gSelectionChunkMask = mask;
    gSelectionChunkMax = maxRun;
    gSelectionChunkCopy = copy;
    gSelectionChunkRun = n;
    gSelectionChunkCopied = i;
    gSelectionChunkFlags = flags;
    if (done) {
        gSelectionChunkIndex = 0;
        return 1;
    }
    gSelectionChunkIndex++;
    return 0;
}
