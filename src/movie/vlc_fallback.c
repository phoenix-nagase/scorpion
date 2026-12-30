#include "types.h"

typedef struct VlcEntry { u16 bits, first, second, third; } VlcEntry;
extern unsigned gVlcBits;
extern int gVlcShift, gVlcBlock, gVlcCr, gVlcCb, gVlcY;
extern u16 *gVlcInput;
extern VlcEntry gDcChroma[], gDcLuma[];
extern VlcEntry gVlcShort[], gVlcLong[];
extern char gMovieVlcError[];
int decodeMovieDc(void);
void bootPrintf(char *, ...);

int decodeMovieVlcFallback(u16 *in, u16 *output) {
    register u16 *out __asm__("$16") = output; /* FAKE(asm): preserve register allocation */
    register int quant __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int size __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register unsigned a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register unsigned b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register VlcEntry *entry __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register u16 *dest __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int dc __asm__("$3"); /* FAKE(asm): preserve register allocation */

    __asm__ volatile("" : "=r"(out) : "0"(out)); /* FAKE(asm): preserve load and argument order */
    gVlcY = 0;
    gVlcCr = 0;
    gVlcCb = 0;
    gVlcBlock = 0;
    size = *in;
    *out++ = *in++;
    *out++ = *in++;
    quant = *in++;
    if (*in++ != 3) {
        bootPrintf(gMovieVlcError);
        return 0;
    }
    gVlcShift = 0;
    v = in[0];
    gVlcInput = in + 2;
    u = in[1];
    gVlcBits = (v << 16) | u;
    dc = decodeMovieDc();
    dest = out++;
    a = quant << 10;
    if (dc < 0) goto negative; /* FAKE(goto): retain shared dispatch tails. */
positive:
    v = a | dc;
    goto store; /* FAKE(goto): retain shared dispatch tails. */
negative:
    v = dc + 1024;
merge:
    v = a | v;
store:
    *dest = v;

next:
    b = gVlcBits;
    u = (int)gVlcShort;
    v = (b >> 19) << 3;
    entry = (VlcEntry *)(v + u);
    __asm__("" : "=r"(entry) : "0"(entry)); /* FAKE(asm): preserve load and argument order */
    if (entry->first) {
        v = entry->bits;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        a = entry->bits;
        u = gVlcShift;
        b <<= v;
        a += u;
        v = a & 16;
        gVlcBits = b;
        gVlcShift = a;
        if (v) {
            u = (unsigned)gVlcInput;
            gVlcInput = (u16 *)(u + 2);
            v = *(u16 *)u;
            u = a & 15;
            gVlcShift = u;
            v <<= u;
            gVlcBits = v | b;
        }
    } else {
        v = (b >> 15) << 3;
        u = (int)gVlcLong;
        entry = (VlcEntry *)(v + u);
        v = gVlcShift;
        b <<= 8;
        gVlcBits = b;
        a = v + 8;
        v = a & 16;
        gVlcShift = a;
        if (v) {
            u = (unsigned)gVlcInput;
            gVlcInput = (u16 *)(u + 2);
            v = *(u16 *)u;
            u = a & 15;
            gVlcShift = u;
            v <<= u;
            gVlcBits = v | b;
        }
        a = entry->bits;
        v = gVlcBits;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        b = entry->bits;
        u = gVlcShift;
        a = v << a;
        b += u;
        v = b & 16;
        gVlcBits = a;
        gVlcShift = b;
        if (v) {
            u = (unsigned)gVlcInput;
            gVlcInput = (u16 *)(u + 2);
            v = *(u16 *)u;
            u = b & 15;
            gVlcShift = u;
            v <<= u;
            gVlcBits = v | a;
        }
    }
    switch (*out = entry->first) {
    case 0x7C1F:
        goto escape; /* FAKE(goto): retain shared dispatch tails. */
    case 0xFE00:
endBlock:
        out++;
        v = gVlcBits;
        u = (unsigned)v >> 22;
        if (u == 1023)
            goto finish; /* FAKE(goto): retain shared dispatch tails. */
        dc = decodeMovieDc();
        __asm__ volatile("" : "=r"(dc) : "0"(dc)); /* FAKE(asm): preserve load and argument order */
        dest = out++;
        a = quant << 10;
        if (dc >= 0) goto positive; /* FAKE(goto): retain shared dispatch tails. */
        v = dc + 1024;
        goto merge; /* FAKE(goto): retain shared dispatch tails. */
    }
    out++;
    switch (*out = entry->second) {
    case 0x7C1F:
        goto escape; /* FAKE(goto): retain shared dispatch tails. */
    case 0xFE00:
        goto endBlock; /* FAKE(goto): retain shared dispatch tails. */
    case 0:
        goto next; /* FAKE(goto): retain shared dispatch tails. */
    }
    out++;
    switch (*out = entry->third) {
    case 0x7C1F:
        goto escape; /* FAKE(goto): retain shared dispatch tails. */
    case 0xFE00:
        goto endBlock; /* FAKE(goto): retain shared dispatch tails. */
    case 0:
        goto next; /* FAKE(goto): retain shared dispatch tails. */
    }
    out++;
    goto next; /* FAKE(goto): retain shared dispatch tails. */
escape:
    *out = ((u16 *)&gVlcBits)[1];
    u = gVlcBits;
    a = (unsigned)gVlcInput;
    u <<= 16;
    v = a + 2;
    gVlcBits = u;
    gVlcInput = (u16 *)v;
    v = *(u16 *)a;
    a = gVlcShift;
    v <<= a;
    gVlcBits = v | u;
    out++;
    goto next; /* FAKE(goto): retain shared dispatch tails. */
finish:
    v = 0xFE00;
    for (u = 63; u >= 0; u--)
        *out++ = v;
    return size + 1;
}
