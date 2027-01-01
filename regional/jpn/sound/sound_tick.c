#include "cd.h"

extern void stopSoundDriver(void);
extern void (*gPreviousTickHandler)(void);
extern int gSoundTickLocked, gSoundTickMode, gSoundUsesRestart, gSoundTimer;
extern int gSoundEvent, gSoundTickCounter;
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern DmaCallback VSyncCallback(DmaCallback);
extern DmaCallback InterruptCallback(int, DmaCallback);
extern void disableTimerEvent(int), closeTimerEvent(int);

void stopSoundTick(void) {
    if (!gSoundTickLocked || gSoundTickMode) {
        if (gSoundUsesRestart) {
            VSyncCallback(0);
            gSoundUsesRestart = 0;
        } else {
            EnterCriticalSection();
            if (gSoundTickCounter) {
                disableTimerEvent(gSoundEvent);
                closeTimerEvent(gSoundEvent);
                gSoundTickCounter = 0;
            } else {
                if (gSoundTimer == 0) InterruptCallback(0, gPreviousTickHandler);
                else InterruptCallback(gSoundTimer, 0);
                gSoundTimer = -1;
            }
            ExitCriticalSection();
        }
    }
}

void closeSoundDriver(void) {
    stopSoundDriver();
}
