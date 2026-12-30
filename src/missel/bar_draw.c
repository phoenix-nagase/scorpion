#include "scene.h"
#include "types.h"
typedef struct {
    int attr;
    short x, y, w, h;
    u8 r, g, b, pad;
} Bar;
extern Bar gSelectionTimingBars[], gSelectionTimingTicks[], gSelectionTimingTotal;
extern int gSelectionWorkEnd, gSelectionWorkStart, gSelectionTimes[];
extern unsigned gSelectionFrameTimes[];
extern int gSelectionFrame;
extern void drawMenuHex(int, int, int, int), drawMenuDecimal(int, int, int, int, int);
extern void gsSortBox(Bar *, SelectionOT *, int);

void drawSelectionBars(void) {
    int elapsed;
    unsigned i;
    elapsed = gSelectionWorkEnd - gSelectionWorkStart;
    gSelectionTimingBars[0].w = gSelectionFrameTimes[0] / 2 * 2;
    gSelectionTimingBars[1].w = gSelectionFrameTimes[1] / 2 * 2;
    gSelectionTimingBars[2].w = gSelectionFrameTimes[2] / 2 * 2;
    gSelectionTimingBars[3].w = gSelectionFrameTimes[3] / 2 * 2;
    gSelectionTimingBars[4].w = gSelectionFrameTimes[4] / 2 * 2;
    gSelectionTimingTotal.w = (gSelectionTimes[0] / 2) * 2;
    drawMenuHex(32, 432, elapsed, 8);
    drawMenuDecimal(192, 432, elapsed / 240, 4, 0);
    for (i = 0; i < 10; i++) gsSortBox(&gSelectionTimingTicks[i], &gSelectionSmallTable[gSelectionFrame], 0);
    gsSortBox(&gSelectionTimingTotal, &gSelectionSmallTable[gSelectionFrame], 0);
    for (i = 0; i < 5; i++) gsSortBox(&gSelectionTimingBars[i], &gSelectionSmallTable[gSelectionFrame], 0);
}
