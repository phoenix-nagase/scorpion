#include "types.h"

u8 *unpackTitle(u8 *src, u8 *dst) {
    int bits = *src++;
    int mask = (1 << bits) - 1;
    int maxRun = 1 << (16 - bits);
    u8 flags;
    register int token __asm__("$3"); /* FAKE(asm): retain both bytes in v1 */
    register int distance __asm__("$7"); /* FAKE(asm): keep the copy distance in a3 */
    register int n __asm__("$6"); /* FAKE(asm): hold the run length in a2 */
    int i, literal;
    u8 *copy;
    register int word __asm__("$2"); /* FAKE(asm): reuse v0 for the high byte and masked token */

    /* FAKE(goto): the first flag bit is consumed before entering the token loop */
next:
    flags = *src++;
    if (flags) {
        literal = flags & 1;
        flags >>= 1;
        if (!flags)
            goto next;
    more:
        if (literal) {
            *dst++ = *src++;
        } else {
            token = *src++;
            word = token << 8;
            token = *src++ + word;
            word = token & 0xFFFF;
            distance = word & mask;
            if (!distance) {
                distance = mask + 1;
                __asm__("" : "=r"(token) : "0"(token)); /* FAKE(asm): repeat the mask on a full-window reference */
                word = token & 0xFFFF;
            }
            copy = dst - distance;
            n = word >> bits;
            if (!n)
                n = maxRun;
            for (i = 0; i < n; i++)
                *dst++ = *copy++;
        }
        literal = flags & 1;
        flags >>= 1;
        if (flags)
            goto more;
        __asm__(""); /* FAKE(asm): preserve the separate jump to the next flag byte */
        goto next;
    }
    return dst;
}
