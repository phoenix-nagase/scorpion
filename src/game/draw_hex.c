#include "types.h"

extern int drawDebugText(int, int, char *);

s16 drawHex(int x, int y, int number, int digits) {
    char text[10];
    char table[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
    char *out;
    u16 i;
    if (digits >= 10) return -1;
    /* Retail reserves eight hex digits despite the upper bound above. */
    text[8] = 0;
    out = &text[8];
    for (i = 0; i < digits;) {
        int digit;
        --out;
        digit = table[number & 15];
        i++;
        *out = digit;
        number >>= 4;
    }
    return drawDebugText(x, y, out);
}
