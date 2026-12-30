#include "types.h"

typedef struct VlcEntry {
    u16 bits, first, second, third;
} VlcEntry;

extern VlcEntry gVlcShort[], gVlcLong[];

#define ADVANCE(n) do { \
    bits <<= (n); \
    shift += (n); \
    if (shift & 16) { \
        shift &= 15; \
        bits |= *stream++ << shift; \
    } \
} while (0)

int decodeMovieVlc(u16 *input, u16 *out) {
    unsigned size, quant, id;
    int dc;
    VlcEntry *entry;
    register unsigned bits __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register unsigned shift __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register unsigned v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register unsigned u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register unsigned q __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register u16 *dest __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register u16 *in __asm__("$4") = input; /* FAKE(asm): preserve register allocation */
    register u16 *stream __asm__("$8"); /* FAKE(asm): preserve register allocation */

    size = *in;
    *out++ = *in++;
    *out++ = *in++;
    quant = *in++;
    id = *in++;
    if (id == 1)
        goto decode; /* FAKE(goto): retain shared dispatch tails. */
    if (id != 2)
        return 0;
decode:
    stream = in + 2;
    shift = 10;
    dest = out++;
    q = quant << 10;
    v = in[0];
    u = in[1];
    bits = (v << 16) | u;
    dc = bits >> 22;
    bits <<= 10;
    v = q | (dc < 0 ? dc + 1024 : dc);
    *dest = v;
next:
    entry = &gVlcShort[bits >> 19];
    if (!entry->first) {
        entry = &gVlcLong[bits >> 15];
        ADVANCE(8);
    }
    ADVANCE(entry->bits);

    switch (*out = entry->first) {
    case 0x7C1F:
        goto escape; /* FAKE(goto): retain shared dispatch tails. */
    case 0xFE00:
    endBlock:
        out++;
        dc = bits >> 22;
        if (dc == 0x1FF)
            goto finish; /* FAKE(goto): retain shared dispatch tails. */
        ADVANCE(10);
        dest = out++;
        q = quant << 10;
        v = q | (dc < 0 ? dc + 1024 : dc);
        *dest = v;
        goto next; /* FAKE(goto): retain shared dispatch tails. */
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
    *out = bits >> 16;
    bits <<= 16;
    bits |= *stream++ << shift;
    out++;
    goto next; /* FAKE(goto): retain shared dispatch tails. */
finish:
    v = 0xFE00;
    for (u = 63; (int)u >= 0; u--)
        *out++ = v;
    return size + 1;
}
