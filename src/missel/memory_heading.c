#include "types.h"

extern int drawMenuHex(u16, u16, unsigned, int);
extern int func_80028160(u16, u16, const char *);
extern char gMemoryDivider[], gMemorySpace[];

void func_8002D340(unsigned in, u16 mode, u16 rows, u16 left, u16 y) {
    unsigned i, width;
    u16 x;
    register unsigned arg __asm__("$4") = in; /* FAKE(asm): defer the copy until mode is saved */
    unsigned addr;
    __asm__("" : "=r"(arg) : "0"(arg), "r"(mode)); /* FAKE(asm): establish the save order */
    addr = arg;
    switch (mode) {
    case 1: addr &= ~1; break;
    case 2: addr &= ~3; break;
    }
    x = left;
    x += drawMenuHex(x, y, addr >> 8, 6);
    x += func_80028160(x, y, gMemoryDivider);
    switch (mode) {
    case 0:
        for (i = 0; i < 8; i++) {
            x += func_80028160(x, y, gMemorySpace);
            x += drawMenuHex(x, y, addr + i, 2);
        }
        break;
    case 1:
        i = 0;
        x += 32;
        for (; i < 4;) {
            x += func_80028160(x, y, gMemorySpace);
            width = drawMenuHex(x, y, addr + i * 2, 2);
            i++;
            x = x + width + 48;
        }
        break;
    case 2:
        i = 0;
        x += 96;
        for (; i < 2;) {
            x += func_80028160(x, y, gMemorySpace);
            width = drawMenuHex(x, y, addr + i * 4, 2);
            i++;
            x = x + width + 144;
        }
        break;
    }
}
