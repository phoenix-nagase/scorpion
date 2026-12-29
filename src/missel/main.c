#include "gpu.h"

extern void ResetCallback(void), initSelection(void), setupSelectionMenu(void), ExitCriticalSection(void);
extern void gsSetWorkBase(void *), func_8002630C(void), updateSelectionViews(void), updateSelectionCd(void);
extern void func_8003F9E0(void), advanceSequences(void), drawSelectionLabels(void), drawSelectionCharacters(void);
extern void flipSelectionBuffers(void), renderSelectionViews(void), stopSoundTick(void), closeSoundDriver(void);
extern void func_80040F2C(int), stopPadState(void), StopCallback(void);
extern int gsActiveBuffer(void), func_80040EC0(int), VSync(int), ResetGraph(int);
extern void *func_8004A0F4(void);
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
        func_8002630C();
        gSelectionFrameTimes.input = func_80040EC0(0xF2000001);
        updateSelectionViews();
        gSelectionFrameTimes.render = func_80040EC0(0xF2000001);
        updateSelectionCd();
        if (!gSelectionDone) {
            func_8003F9E0();
            advanceSequences();
        }
        drawSelectionLabels();
        drawSelectionCharacters();
        gSelectionFrameTimes.end = func_8004A0F4();
        gSelectionFrameTimes.draw = func_80040EC0(0xF2000001);
        gSelectionDrawStart = func_80040EC0(0xF2000001);
        DrawSync(0);
        gSelectionDrawEnd = func_80040EC0(0xF2000001);
        VSync(0);
        flipSelectionBuffers();
        gSelectionFrameTimes.flip = func_80040EC0(0xF2000001);
        renderSelectionViews();
    } while (!gSelectionDone);
    stopSoundTick();
    closeSoundDriver();
    func_80040F2C(0xF2000001);
    stopPadState();
    ResetGraph(3);
    StopCallback();
}
