#include "types.h"

extern u16 *biosKrom2RawAdd(int);

void expandCueGlyph(u8 *out, int code) {
    /* FAKE(asm): preserve the original register allocation */
    register u8 *pixels __asm__("$16") = out;
    register unsigned value __asm__("$2");
    register int temp __asm__("$3");
    register u8 *dest __asm__("$4");
    register int i __asm__("$5");
    register u16 *src __asm__("$6");

    src = biosKrom2RawAdd(code);
    i = 0;
    do {
#define PAIR(shift) \
        value = *src; \
        temp = (value >> (shift)) & 1; \
        __asm__("" : : : "memory"); /* FAKE(asm): reload glyph bits */ \
        value = *src; \
        dest = pixels + i; \
        value &= 1 << ((shift) - 1); \
        i++; \
        if (value) temp |= 16; \
        *dest = temp

        PAIR(7);
        PAIR(5);
        PAIR(3);
        temp = *src;
        dest = pixels + i;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = *src;
        temp = (temp & 1) << 4;
        value = (value >> 1) & 1;
        *dest = value | temp;
        value = *src;
        i++;
        temp = value >> 15;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = *src;
        dest = pixels + i;
        value &= 0x4000;
        i++;
        if (value) temp |= 16;
        *dest = temp;
        PAIR(13);
        PAIR(11);
        PAIR(9);
        src++;
    } while (i < 120);
}
