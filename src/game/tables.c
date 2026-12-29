#include "types.h"

extern void gsClearOT(int, int, void *);
extern u8 D_8008FDE0;
extern u8 D_80093F2C;
extern u8 D_80093F4C;
extern u8 D_8009E498;
extern u8 D_8009F240;
extern u8 D_8009F244;
extern u8 D_8009F26C;
extern u8 D_8009F270;
extern unsigned char *gAimTable;
extern unsigned char gTextOrderTables;

void initMissionTables(void) {
    s32 offset;
    s32 stride;
    s32 index;

    index = 0;
    do {
        offset = index * 0x14;
        *(int *)(&gTextOrderTables + offset) = (int)(0xB);
        *(int *)(&D_8009E498 + offset) = (int)((index << 0xD) + &D_8008FDE0);
        *(int *)(&D_8009F240 + offset) = (int)(2);
        stride = index * 0x10;
        *(int *)(&D_8009F244 + offset) = (int)(stride + &D_80093F2C);
        *(int *)(&D_8009F26C + offset) = (int)(2);
        *(int *)(&D_8009F270 + offset) = (int)(stride + &D_80093F4C);
        gsClearOT(0, 0, offset + &gTextOrderTables);
        gsClearOT(0, 0, offset + &D_8009F240);
        gsClearOT(0, 0, offset + &D_8009F26C);
        index += 1;
    } while (index < 2);
    gAimTable = &gTextOrderTables;
}
