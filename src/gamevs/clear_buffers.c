#include "types.h"

extern void DrawSync(int);
extern void gsClearOT(int, int, void *);
extern void gsDrawOT(void *);
extern void gsSetWorkBase(void *);
extern void gsSortClear(int, int, int, void *);
extern void gsSwapBuffers(void);
extern u8 D_80085268;
extern u8 D_80089830;
extern u8 D_800A9830;
extern unsigned char gTextOrderTables;

void clearVersusBuffers(void) {
    gsSetWorkBase(&D_80089830);
    gsClearOT(0, 0, &gTextOrderTables);
    gsSortClear(0, 0, 0, &gTextOrderTables);
    gsDrawOT(&gTextOrderTables);
    DrawSync(0);
    gsSwapBuffers();
    gsSetWorkBase(&D_800A9830);
    gsClearOT(0, 0, &D_80085268);
    gsSortClear(0, 0, 0, &D_80085268);
    gsDrawOT(&D_80085268);
    DrawSync(0);
}
