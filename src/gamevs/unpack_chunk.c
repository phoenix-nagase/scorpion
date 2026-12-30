#include "types.h"

extern short gVsChunkIndex;
extern unsigned gVsChunkLimit;
extern int gVsChunkState;
extern u8 *gVsChunkSrc, *gVsChunkDst;
extern int gVsChunkBits, gVsChunkMask, gVsChunkMax;
extern u8 *gVsChunkCopy;
extern int gVsChunkRun, gVsChunkCopied;
extern u8 gVsChunkFlags;

u8 *unpackVs(u8 *, u8 *);

int unpackVersusChunk(u8 *input, u8 *output, unsigned limit) {
    unsigned budget, written;
    unsigned state; int bits, mask;
    register int maxRun __asm__("$25"); /* FAKE(asm): preserve register allocation */
    u8 *src, *dst;
    register u8 *copy __asm__("$12"); /* FAKE(asm): preserve register allocation */
    int n;
    register int i __asm__("$13"); /* FAKE(asm): preserve register allocation */
    u8 flags;
    u16 token;
    register int distance __asm__("$2"); /* FAKE(asm): preserve register allocation */
    int literal, done;
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */

    if (!limit) {
        unpackVs(input, output);
        return 1;
    }
    v = gVsChunkIndex;
    budget = gVsChunkLimit;
    state = gVsChunkState;
    src = gVsChunkSrc;
    dst = gVsChunkDst;
    bits = gVsChunkBits;
    mask = gVsChunkMask;
    maxRun = gVsChunkMax;
    copy = gVsChunkCopy;
    i = gVsChunkCopied;
    flags = gVsChunkFlags;
    n = gVsChunkRun;
    u = 1;
    if (!v) {
        __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
        src = input;
        dst = output;
        bits = *src;
        budget = limit;
        state = 0;
        src++;
        v = 16;
        mask = (u << bits) - 1;
        maxRun = u << (v - bits);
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
                u = *src++;
                v = *src++;
                u = v + (u << 8);
                token = u;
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
                u8 byte = *copy;
                __asm__("" : "=r"(i) : "0"(i), "r"(byte)); /* FAKE(asm): preserve load and argument order */
                i++;
                copy++;
                *dst++ = byte;
                written++;
            } else state = 1;
            break;
        }
    }
    gVsChunkLimit = budget;
    gVsChunkState = state;
    gVsChunkSrc = src;
    gVsChunkDst = dst;
    gVsChunkBits = bits;
    gVsChunkMask = mask;
    gVsChunkMax = maxRun;
    gVsChunkCopy = copy;
    gVsChunkRun = n;
    gVsChunkCopied = i;
    gVsChunkFlags = flags;
    if (done) {
        gVsChunkIndex = 0;
        return 1;
    }
    gVsChunkIndex++;
    return 0;
}
