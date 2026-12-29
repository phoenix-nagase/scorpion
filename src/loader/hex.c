#include "types.h"

typedef struct { u8 digit[16]; } LoaderDigits;
extern LoaderDigits gLoaderHexDigits;
s16 addLoaderText(u16, u16, u8 *);

s16 addLoaderHex(u16 x, u16 y, int value, int width) {
    u8 buffer[10];
    LoaderDigits digits = gLoaderHexDigits;
    u8 *p;
    u16 i;

    if (width > 9)
        return -1;
    buffer[8] = 0;
    __asm__(""); /* FAKE(asm): store the terminator before forming the pointer. */
    p = buffer + 8;
    for (i = 0; i < width; i++) {
        *--p = digits.digit[value & 15];
        value >>= 4;
    }
    return addLoaderText(x, y, p);
}
