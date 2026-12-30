#include "types.h"

u8 *unpackVs(u8 *src, u8 *dst) {
    register int bits __asm__("$10"); /* FAKE(asm): preserve register allocation */
    register int mask __asm__("$9"); /* FAKE(asm): preserve register allocation */
    register int maxRun __asm__("$11"); /* FAKE(asm): preserve register allocation */
    register unsigned flags __asm__("$8"); /* FAKE(asm): preserve register allocation */
    register int distance __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register u8 *copy __asm__("$7"); /* FAKE(asm): preserve register allocation */
    register int n __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register u8 byte __asm__("$2"); /* FAKE(asm): preserve register allocation */
    int pad[1]; /* FAKE(pad): preserve the original stack frame. */

    bits = *src++;
    flags = *src;
    u = 1;
    v = 16;
    src++;
    mask = (u << bits) - 1;
    v -= bits;
    maxRun = u << v;
    while (flags) {
        for (;;) {
            u = flags & 1;
            flags >>= 1;
            if (!(u8)flags) break;
            if (u) {
                byte = *src++;
                *dst++ = byte;
            }
            else {
                u = *src++;
                v = u << 8;
                u = *src;
                u += v;
                v = (u16)u;
                distance = v & mask;
                src++;
                if (!distance) distance = mask + 1;
                v = (u16)u;
                n = v >> bits;
                copy = dst - distance;
                if (!n) n = maxRun;
                for (i = 0; i < n;) {
                    byte = *copy++;
                    i++;
                    *dst++ = byte;
                }
            }
        }
        flags = *src++;
    }
    return dst;
}
