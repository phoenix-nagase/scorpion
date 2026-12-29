#include "types.h"

extern int drawDebugText(u16, int, char *);
extern int drawHex(u16, int, int, int);
extern char gColumnPrefix[], gColumnSeparator[];

void drawColumnLabels(u32 start, u16 type, u16 rows, u16 x0, u16 y0) {
    /* FAKE(asm): preserve the original register allocation */
    register u16 mode __asm__("$20") = type;
    u16 y = y0;
    register u32 address __asm__("$19") = start; /* FAKE(asm): pin the aligned address */
    u16 x;
    register unsigned i __asm__("$17"); /* FAKE(asm): retain the loop registers */
    register int line __asm__("$18");
    register int kind __asm__("$5");
    switch (mode) {
    case 1: address &= ~1; break;
    case 2: address &= ~3; break;
    }
    x = x0;
    x += drawHex(x, y, address >> 8, 6);
    x += drawDebugText(x, y, gColumnPrefix);
    kind = mode;
    switch (kind) {
    case 0:
        i = 0;
        line = y;
        do {
            x += drawDebugText(x, line, gColumnSeparator);
            x += drawHex(x, line, address + (i << 0), 2);
            i++;
        } while (i < 8);
        break;
    case 1:
        i = 0;
        x += 16;
        line = y;
        do {
            x += drawDebugText(x, line, gColumnSeparator);
            x += drawHex(x, line, address + (i << 1), 2);
            i++;
            x += 24;
        } while (i < 4);
        break;
    case 2:
        i = 0;
        x += 48;
        line = y;
        do {
            x += drawDebugText(x, line, gColumnSeparator);
            x += drawHex(x, line, address + (i << 2), 2);
            i++;
            x += 72;
        } while (i < 2);
        break;
    }
}
