#include "selection_view.h"

int gSelectionPaused;
extern int gSelectionCurrentView, gSelectionPadLock, gSelectionUpdateTime;
extern volatile unsigned short gSelectionPadHeld[], gScorePortPressed[];
extern void gsClearOT(int, int, SelectionOT *), setupSelectionView(int), GsSetView2(int *);
extern void GsSetProjection(int), stepSelectionMenu(void), func_8002D0E4(void), func_8002D118(void);
extern int readSoundCounter(int);

void updateSelectionViews(void) {
    unsigned i;
    for (i = 0; i < gSelectionViewCount; i++) {
        gsClearOT(0, 0, gSelectionViews[i].tables[gSelectionFrame]);
    }
    gsClearOT(0, 0, &gSelectionSmallTable[gSelectionFrame]);
    for (i = 0; i < 1; i++) {
        gSelectionCurrentView = gSelectionViewOrder[i];
        setupSelectionView(gSelectionCurrentView);
        GsSetView2(gSelectionViews[gSelectionCurrentView].view);
        GsSetProjection(gSelectionViews[gSelectionCurrentView].projection);
    }
    if (gSelectionPadLock) {
        gSelectionPadHeld[0] = 0;
        gSelectionPadHeld[1] = 0;
        gScorePortPressed[0] = 0;
        gScorePortPressed[1] = 0;
        gSelectionPadLock--;
    }
    if (!gSelectionPaused) {
        stepSelectionMenu();
        func_8002D0E4();
    }
    gSelectionUpdateTime = readSoundCounter(0xF2000001);
    func_8002D118();
}
