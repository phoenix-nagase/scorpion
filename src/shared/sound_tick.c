#include "cd.h"

extern void initializeSound(int);
extern void stopSoundDriver(void);
extern void advanceSequences(void);
extern void (*gPreviousTickHandler)(void);
extern int gSoundTickPhase;

void SsInit(void) {
    initializeSound(1);
}

void SsHotInit(void) {
    initializeSound(0);
}

extern int gSoundTickLocked, gSoundTickActive, gSoundUsesRestart, gSoundTimer;
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern void RestartCallback(int); /* PROTO: caller supplies zero */
extern DmaCallback InterruptCallback(int, DmaCallback);

void stopSoundTick(void) {
    if (!gSoundTickLocked) {
        gSoundTickActive = 0;
        EnterCriticalSection();
        if (gSoundUsesRestart) {
            RestartCallback(0);
            gSoundUsesRestart = 0;
        } else if (gSoundTimer != -1) {
            if (gSoundTimer == 0) InterruptCallback(0, gPreviousTickHandler);
            else InterruptCallback(gSoundTimer, 0);
            gSoundTimer = -1;
        }
        ExitCriticalSection();
    }
}

void closeSoundDriver(void) {
    stopSoundDriver();
}

void soundTick(void) {
    if (gPreviousTickHandler) gPreviousTickHandler();
    advanceSequences();
}

void soundHalfTick(void) {
    if (!gSoundTickPhase) {
        gSoundTickPhase = 1;
    } else {
        gSoundTickPhase = 0;
        advanceSequences();
    }
}
