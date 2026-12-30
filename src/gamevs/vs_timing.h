#ifndef GAMEVS_VS_TIMING_H
#define GAMEVS_VS_TIMING_H

#include "types.h"

typedef struct {
    int tag;
    u8 r, g, b, code;
    short x0, y0, x1, y1, x2, y2, x3, y3;
} TimingBar;

typedef struct {
    int attr;
    short x0, y0, x1, y1;
    u8 r, g, b, pad;
} TimingLine;

extern TimingBar gVsTimeBars[];
extern TimingLine gVsTimeLines[];
extern u8 gVsTimeColors[][3];
extern int gVsTimeCount, gVsTimeStart;
extern void *gAimTable;
void SetPolyF4(TimingBar *);
void SetShadeTex(TimingBar *, int);
void gsSortPolygon(TimingBar *, void *, int);
void GsSortLine(TimingLine *, void *, int);
int readSoundCounter(int);
void DrawSyncCallback(void *);

#endif
