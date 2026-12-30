#include "vs_timing.h"

void sortVsTiming(void *ot) {
    int i;
    register void *table __asm__("$5"); /* FAKE(asm): preserve register allocation */

    table = gAimTable;
    GsSortLine(&gVsTimeLines[0], table, 0);
    table = gAimTable;
    GsSortLine(&gVsTimeLines[1], table, 0);
    table = gAimTable;
    GsSortLine(&gVsTimeLines[2], table, 0);
    table = gAimTable;
    GsSortLine(&gVsTimeLines[3], table, 0);
    for (i = gVsTimeCount - 1; i >= 0; i--)
        gsSortPolygon(&gVsTimeBars[i], ot, 0);
    gsSortPolygon(&gVsTimeBars[7], ot, 0);
    gVsTimeCount = 0;
    gVsTimeStart = -100;
}
