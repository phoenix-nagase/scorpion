#include "types.h"

extern int drawHex(u16, u16, int, int);

typedef struct { u16 y, pad; } RowY; /* FAKE(var): read the low halfword of the stack argument */

void drawMemoryRows(u32 address, u16 mode, u16 count, int x0, RowY input) {
    u16 rows[6]; /* FAKE(pad): keep the row count in the original frame slot */
    int base = (rows[0] = count, x0);
    u8 *bytes = (u8 *)address;
    u16 *half = (u16 *)(address & ~1);
    u32 *words = (u32 *)(address & ~3);
    u16 y = input.y;
    unsigned i;
    /* FAKE(asm): preserve the original register allocation */
    register unsigned j __asm__("$16");
    register int next __asm__("$2");
    register int x __asm__("$17");
    register int limit __asm__("$2");
    limit = rows[0];
    x = base;
    i = 0;
    if (!limit) return;
    do {
        switch (mode) {
        case 0:
            x = x + drawHex(x, y, (int)bytes, 8) + 8;
            j = 0;
            do {
                next = x + drawHex(x, y, *bytes++, 2);
                j++;
                x = next + 8;
            } while (j < 8);
            break;
        case 1:
            x = x + drawHex(x, y, (int)half, 8) + 8;
            j = 0;
            do {
                next = x + drawHex(x, y, *half++, 4);
                j++;
                x = next + 16;
            } while (j < 4);
            break;
        case 2:
            x = x + drawHex(x, y, (int)words, 8) + 8;
            j = 0;
            do {
                next = x + drawHex(x, y, *words++, 8);
                j++;
                x = next + 32;
            } while (j < 2);
            break;
        }
        i++;
        limit = rows[0];
        y += 8;
        x = base;
    } while (i < limit);
}
