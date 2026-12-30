#include "types.h"

u8 *unpackFlight(u8 *src, u8 *dst) {
    /* FAKE(asm): preserve the original register allocation */
    register int bits __asm__("$10") = *src++;
    register int flags __asm__("$8") = *src;
    register int token __asm__("$3");
    register int word __asm__("$2");
    register int mask __asm__("$9");
    register int maxRun __asm__("$11");
    register int distance __asm__("$7");
    register int n __asm__("$6");

    __asm__("" : : "r"(flags)); /* FAKE(asm): preserve load and argument order */
    token = 1;
    word = 16;
    src++;
    mask = (token << bits) - 1;
    word -= bits;
    maxRun = token << word;
    if (flags) {
        token = flags & 1;
        goto shift; /* FAKE(goto): preserve the shared control path */
        do {
            if (token) {
                *dst++ = *src++;
            } else {
                token = *src++;
                word = token << 8;
                token = *src++ + word;
                word = token & 0xffff;
                distance = word & mask;
                if (!distance) {
                    distance = mask + 1;
                    __asm__("" : "=r"(token) : "0"(token)); /* FAKE(asm): preserve load and argument order */
                }
                word = token & 0xffff;
                n = word >> bits;
                distance = (int)dst - distance;
                if (!n) n = maxRun;
                for (token = 0; token < n; ++token)
                    *dst++ = *(u8 *)distance++;
            }
more:
            token = flags & 1;
shift:
            flags = (unsigned)flags >> 1;
            if ((u8)flags) continue;
            flags = *src++;
            if (flags) goto more; /* FAKE(goto): preserve the shared control path */
            break;
        } while (1);
    }
    return dst;
}
