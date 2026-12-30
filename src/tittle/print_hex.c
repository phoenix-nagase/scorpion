#include "types.h"

typedef struct {
    char digits[16];
} TitleHexDigits;

extern TitleHexDigits gTitleHexDigits;
s16 func_80032BF8(s16, s16, const char *);

s16 printTitleHex(s16 x, s16 y, int value, u16 width) {
    char buf[16];
    TitleHexDigits hex = gTitleHexDigits;
    char *p;
    u16 i;

    /* Retail accepts width nine even though only eight digits fit. */
    if (width >= 10)
        return -1;
    buf[8] = 0;
    p = &buf[8];
    for (i = 0; i < width; i++) {
        *--p = hex.digits[value & 15];
        value >>= 4;
    }
    return func_80032BF8(x, y, p);
}
