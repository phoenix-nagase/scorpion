#include "gpu.h"

extern int *gSharedState;

void resetStopSettings(void) {
    gSharedState = (int *)0x80010000;
    gSharedState[0x11c / 4] = 1;
    gSharedState[2] = 1;
    gSharedState[3] = 0;
    gSharedState[4] = 0;
    gSharedState[5] = 0;
    gSharedState[6] = 0;
    gSharedState[7] = 0;
    gSharedState[0x13c / 4] = 0;
    gSharedState[0x140 / 4] = 100;
    gSharedState[0x144 / 4] = 100;
    gSharedState[0x148 / 4] = 0;
    gSharedState[0x100 / 4] = gSharedState[0x104 / 4] = 128;
    gSharedState[0x108 / 4] = gSharedState[0x10c / 4] = 0;
    gSharedState[0x110 / 4] = gSharedState[0x114 / 4] = 255;
}

extern void initStopScreen(void), stopSoundCounter(int);
extern int repeatStopPad(void);
extern void runStopFrame(void), updateMenuPlaylist(void);
extern void stopSoundTick(void), closeSoundDriver(void), disableCounterIrq(void);
extern void stopPadState(void), StopCallback(void);
extern int MoveImage(GpuRect *, int, int), ResetGraph(int);
extern int gMenuCdState, gMenuCdSync, gStopCdActive, gStopPadPressed, gStopDone, gStopFrame;
extern u32 gStopClearRow[];

void main(void) {
    int i;
    GpuRect row;
    initStopScreen();
    stopSoundCounter(0xF2000001);
    gMenuCdState = 1;
    gMenuCdSync = 0;
    gStopCdActive = 1;
    for (;;) {
        repeatStopPad();
        if (gStopPadPressed & 0x800) {
            int *state = gSharedState;
            state[0] = 0;
            state[0x1c0 / 4] = 5;
            gStopDone = 1;
        }
        if (gStopDone) break;
        runStopFrame();
        if (gStopCdActive) updateMenuPlaylist();
        gStopFrame++;
    }
    for (i = 0; i < 320; i++) gStopClearRow[i] = 0;
    row.x = 0;
    row.y = 0;
    row.w = 320;
    row.h = 1;
    LoadImage(&row, gStopClearRow);
    for (i = 1; i < 480; i++) {
        MoveImage(&row, 0, i);
        DrawSync(0);
    }
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq();
    stopPadState();
    ResetGraph(3);
    StopCallback();
}
