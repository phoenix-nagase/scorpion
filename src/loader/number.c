#include "types.h"

s16 addLoaderText(u16 x, u16 y, u8 *text);

s16 addLoaderNumber(u16 x, u16 y, int value, u16 width, u16 flags) {
    u8 buffer[10];
    u8 *p;
    int original;
    u16 i;

    if (width > 9) {
        return -1;
    }
    p = &buffer[9];
    original = value;
    value = original < 0 ? -original : original;
    *p = 0;
    p[-1] = '0';
    for (i = 0; i < width; i++) {
        p--;
        if (value) {
            *p = '0' + value % 10;
            value /= 10;
        } else if (i != 0) {
            if (flags & 4) {
                p++;
                break;
            }
            *p = (flags & 1) ? '0' : ' ';
        }
    }
    if (flags & 2) {
        *--p = original < 0 ? '-' : '+';
    }
    return addLoaderText(x, y, p);
}
