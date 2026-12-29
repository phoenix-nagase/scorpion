#include "cd.h"

int readDiscSectors(int count, int sector, u32 destination) {
    DiscPos pos;

    CdIntToPos(sector, &pos);
    CdControl(2, &pos, 0);
    CdRead(count, destination, 0x80);
    return !CdReadSync(0, 0);
}

void copyDiscBytes(u8 *dst, const u8 *src, int size) {
    while (size--) {
        *dst++ = *src++;
    }
}
