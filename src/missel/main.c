#include "gpu.h"

extern void ResetCallback(void), initSelection(void), setupSelectionMenu(void), ExitCriticalSection(void);
extern void gsSetWorkBase(void *), readSelectionPorts(void), updateSelectionViews(void), updateSelectionCd(void);
extern void drawTitleGlyphs(void), advanceSequences(void), drawSelectionLabels(void), drawSelectionCharacters(void);
extern void flipSelectionBuffers(void), renderSelectionViews(void), stopSoundTick(void), closeSoundDriver(void);
extern void disableCounterIrq(int), stopPadState(void), StopCallback(void);
extern int gsActiveBuffer(void), readSoundCounter(int), VSync(int), ResetGraph(int);
extern void *currentPacket(void);
extern void *gSelectionWorkAreas[];
int gSelectionFrameFlag, gSelectionDone, gSelectionDrawStart, gSelectionDrawEnd;
extern int gSelectionFrame;
typedef struct {
    int flip, input, update, render, draw, unused;
    void *start, *end;
} SelectionTimes;
extern SelectionTimes gSelectionFrameTimes;

void main(void) {
    ResetCallback();
    initSelection();
    setupSelectionMenu();
    SetDispMask(1);
    ExitCriticalSection();
    do {
        gSelectionFrameFlag = 0;
        gSelectionFrame = gsActiveBuffer();
        gsSetWorkBase(gSelectionWorkAreas[gSelectionFrame]);
        gSelectionFrameTimes.start = gSelectionWorkAreas[gSelectionFrame];
        readSelectionPorts();
        gSelectionFrameTimes.input = readSoundCounter(0xF2000001);
        updateSelectionViews();
        gSelectionFrameTimes.render = readSoundCounter(0xF2000001);
        updateSelectionCd();
        if (!gSelectionDone) {
            drawTitleGlyphs();
            advanceSequences();
        }
        drawSelectionLabels();
        drawSelectionCharacters();
        gSelectionFrameTimes.end = currentPacket();
        gSelectionFrameTimes.draw = readSoundCounter(0xF2000001);
        gSelectionDrawStart = readSoundCounter(0xF2000001);
        DrawSync(0);
        gSelectionDrawEnd = readSoundCounter(0xF2000001);
        VSync(0);
        flipSelectionBuffers();
        gSelectionFrameTimes.flip = readSoundCounter(0xF2000001);
        renderSelectionViews();
    } while (!gSelectionDone);
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq(0xF2000001);
#ifdef REGION_EUR
    StopCallback();
#endif
    stopPadState();
    ResetGraph(3);
#ifndef REGION_EUR
    StopCallback();
#endif
}
