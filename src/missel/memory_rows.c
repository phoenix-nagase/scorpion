#include "types.h"

extern int drawMenuHex(u16, u16, unsigned, int);

void drawMemoryRows(unsigned addr, u16 mode, u16 rows, u16 left, u16 y) {
    u8 *bytes = (u8 *)addr;
    u16 *halves = (u16 *)(addr & ~1);
    u32 *words = (u32 *)(addr & ~3);
    unsigned i, j;
    u16 x = left;
    for (i = 0; i < rows;) {
        switch (mode) {
        case 0:
            x = x + drawMenuHex(x, y, (unsigned)bytes, 8) + 16;
            for (j = 0; j < 8; j++) x = x + drawMenuHex(x, y, *bytes++, 2) + 16;
            break;
        case 1:
            x = x + drawMenuHex(x, y, (unsigned)halves, 8) + 16;
            for (j = 0; j < 4; j++) x = x + drawMenuHex(x, y, *halves++, 4) + 32;
            break;
        case 2:
            x = x + drawMenuHex(x, y, (unsigned)words, 8) + 16;
            for (j = 0; j < 2; j++) x = x + drawMenuHex(x, y, *words++, 8) + 64;
            break;
        }
        i++;
        y += 16;
        x = left;
    }
}
