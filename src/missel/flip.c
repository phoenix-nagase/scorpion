#include "scene.h"

int gSelectionFrames, gSelectionTimeCount;
extern int gSelectionTimes[];
extern void gsSwapBuffers(void), stopSoundCounter(int), gsSetViewClip(void *), gsDrawOT(SelectionOT *);
extern int readSoundCounter(int);

void flipSelectionBuffers(void) {
    gsSwapBuffers();
    stopSoundCounter(0xF2000001);
    gSelectionFrames++;
}

void drawSelectionTable(void *offset, SelectionOT *ot) {
    gsSetViewClip(offset);
    gsDrawOT(ot);
}

void recordSelectionTime(void) {
    gSelectionTimes[gSelectionTimeCount++] = readSoundCounter(0xF2000001);
}
