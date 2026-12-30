#include "types.h"

extern void DrawSync(int);
extern void gsClearOT(int, int, void *);
extern void gsDrawOT(void *);
extern void gsSetWorkBase(void *);
extern void gsSortClear(int, int, int, void *);
extern void gsSwapBuffers(void);
extern u8 D_80085268;
u8 gVersusPacketsA[0x20000];
u8 gVersusPacketsB[0x20000];
extern unsigned char gTextOrderTables;

void clearVersusBuffers(void) {
    gsSetWorkBase(&gVersusPacketsA);
    gsClearOT(0, 0, &gTextOrderTables);
    gsSortClear(0, 0, 0, &gTextOrderTables);
    gsDrawOT(&gTextOrderTables);
    DrawSync(0);
    gsSwapBuffers();
    gsSetWorkBase(&gVersusPacketsB);
    gsClearOT(0, 0, &D_80085268);
    gsSortClear(0, 0, 0, &D_80085268);
    gsDrawOT(&D_80085268);
    DrawSync(0);
}
