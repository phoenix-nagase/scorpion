#include "gpu.h"
#include "scene.h"

extern void CdInit(int); /* PROTO: this caller passes zero to the parameterless initializer */
extern void initPadBuffers(void);
extern void gsInitGeometry(void);
extern void initGameSoundRegisters(void);
extern void initMenuCards(void);

void initSelectionDevices(void) {
    CdInit(0);
    initPadBuffers();
    gsInitGeometry();
    initGameSoundRegisters();
    initMenuCards();
}

extern int ResetGraph(int);
extern int SetGraphDebug(int);
extern void gsInitGraph(int, int, int, int, int);
extern void gsDefineBuffers(int, int, int, int);
extern short gSelectionDisplayMode;
extern void gsInitViewScale(void);
extern void setSoundCounter(int, int, int);
extern void startSoundCounter(int);
extern void gsClearOT(int, int, SelectionOT *);
extern void gsSortClear(int, int, int, SelectionOT *);
extern void gsDrawOT(SelectionOT *);
extern int VSync(int);
extern void gsSwapBuffers(void);

int gSelectionFrame = 0;

void initSelectionDisplay(void) {
    ResetGraph(0);
    SetGraphDebug(0);
    gsInitGraph(640, 480, 1, 1, 0);
    gsDefineBuffers(0, 0, 0, 0);
    gSelectionDisplayMode = 2;
    gsInitViewScale();
    setSoundCounter(0xF2000001, 2400, 8192);
    startSoundCounter(0xF2000001);
    gSelectionFrame = 0;
    gSelectionSmallTable[0].depth = 4;
    gSelectionSmallTable[0].tags = gSelectionSmallTags[0];
    gSelectionSmallTable[1].depth = 4;
    gSelectionSmallTable[1].tags = gSelectionSmallTags[1];
    gsClearOT(0, 0, &gSelectionSmallTable[0]);
    gsClearOT(0, 0, &gSelectionSmallTable[1]);
    gsSortClear(1, 1, 1, &gSelectionSmallTable[0]);
    gsSortClear(1, 1, 1, &gSelectionSmallTable[1]);
    gsDrawOT(&gSelectionSmallTable[0]);
    DrawSync(0);
    VSync(0);
    gsSwapBuffers();
    gsDrawOT(&gSelectionSmallTable[1]);
    DrawSync(0);
    VSync(0);
    gsSwapBuffers();
}
