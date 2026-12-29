#include "types.h"

extern void gsClearOT(int, int, void *);
extern void gsDefineBuffers(int, int, int, int);
extern void gsInitGraph(int, int, int, int, s32);
extern void gsInitViewScale(void);
extern u8 D_80074A58;
extern s16 D_80085894;
extern char *gAimTable;
extern unsigned char gTextOrderTables;

void initSelectionScreen(void) {
    gsInitGraph(0x280, 0x1E0, 2, 1, 0);
    gsDefineBuffers(0, 0, 0, 0);
    (*(int *)((char *)&gTextOrderTables + 0x0)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x4)) = (int)&D_80074A58;
    (*(int *)((char *)&gTextOrderTables + 0x14)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x18)) = (int) (&D_80074A58 + 0x2000);
    (*(int *)((char *)&gTextOrderTables + 0x28)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x2C)) = (int) (&D_80074A58 + 0x4000);
    (*(int *)((char *)&gTextOrderTables + 0x3C)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x40)) = (int) (&D_80074A58 + 0x6000);
    gAimTable = &gTextOrderTables;
    gsClearOT(0, 0, &gTextOrderTables);
    gsClearOT(0, 0, &gTextOrderTables + 0x14);
    gsClearOT(0, 0, &gTextOrderTables + 0x28);
    gsClearOT(0, 0, &gTextOrderTables + 0x3C);
    gsInitViewScale();
    D_80085894 = 2;
}
