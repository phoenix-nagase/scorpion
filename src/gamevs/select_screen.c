#include "types.h"
#include "scene.h"
#include "../shared/gs_display.h"

extern void gsClearOT(int, int, void *);
extern void gsDefineBuffers(int, int, int, int);
extern void gsInitGraph(int, int, int, int, s32);
extern void gsInitViewScale(void);
u32 gVersusTags[4][2048];
extern SelectionOT *gAimTable;
extern SelectionOT gTextOrderTables[4];

void initSelectionScreen(void) {
    gsInitGraph(0x280, 0x1E0, 2, 1, 0);
    gsDefineBuffers(0, 0, 0, 0);
    gTextOrderTables[0].depth = 11;
    gTextOrderTables[0].tags = gVersusTags[0];
    gTextOrderTables[1].depth = 11;
    gTextOrderTables[1].tags = gVersusTags[1];
    gTextOrderTables[2].depth = 11;
    gTextOrderTables[2].tags = gVersusTags[2];
    gTextOrderTables[3].depth = 11;
    gTextOrderTables[3].tags = gVersusTags[3];
    gAimTable = gTextOrderTables;
    gsClearOT(0, 0, &gTextOrderTables[0]);
    gsClearOT(0, 0, &gTextOrderTables[1]);
    gsClearOT(0, 0, &gTextOrderTables[2]);
    gsClearOT(0, 0, &gTextOrderTables[3]);
    gsInitViewScale();
    gGsDisplayEnv.screen[0] = 2;
#ifdef REGION_EUR
    gGsDisplayEnv.screen[1] = 24;
#endif
}
