#include "selection_view.h"

int gSelectionTimeCount;
extern int gSelectionOffset[];
extern unsigned char gSelectionBackdrop[];
extern int ResetGraph(int);
extern void gsSortClear(unsigned char, unsigned char, unsigned char, SelectionOT *);
extern void drawSelectionTable(void *, SelectionOT *);

void renderSelectionViews(void) {
    unsigned i, n;
    gSelectionTimeCount = 0;
    ResetGraph(1);
    n = gSelectionViewOrder[0];
    gsSortClear(gSelectionBackdrop[0], gSelectionBackdrop[1], gSelectionBackdrop[2],
                  gSelectionViews[n].tables[gSelectionFrame]);
    drawSelectionTable(gSelectionViews[n].offset, gSelectionViews[n].tables[gSelectionFrame]);
    for (i = 1; i < gSelectionViewCount; i++) {
        n = gSelectionViewOrder[i];
        drawSelectionTable(gSelectionViews[n].offset, gSelectionViews[n].tables[gSelectionFrame]);
    }
    drawSelectionTable(gSelectionOffset, &gSelectionSmallTable[gSelectionFrame]);
}
