typedef void (*TickHandler)(void);
extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern TickHandler InterruptCallback(int, TickHandler);
extern void VSyncCallback(TickHandler);
extern void stopSoundCounter(unsigned), setSoundCounter(unsigned, unsigned short, int), startSoundCounter(unsigned);
extern int gSoundTickMode, gSoundUsesRestart, gSoundTimer, gSoundTickLocked, gSoundTickActive;
extern TickHandler gPreviousTickHandler;
extern void soundTick(void), soundHalfTick(void), advanceSequences(void);

void initializeSound(int mode) {
    int i;
    unsigned timer;
    unsigned short count;
    for (i = 1000; --i >= 0;) {}
    switch (gSoundTickMode) {
    case 5:
        if (!mode) gSoundUsesRestart++;
        else {
            timer = 0xF2000003;
            gSoundTimer = 0;
            count = 1;
        }
        break;
    case 3:
        timer = 0xF2000002;
        count = 0x89D0;
        gSoundTimer = 6;
        break;
    case 2:
        timer = 0xF2000002;
        count = 0x44E8;
        gSoundTimer = 6;
        break;
    case 0:
        return;
    default:
        if (gSoundTickLocked) return;
        gSoundTimer = 6;
        timer = 0xF2000002;
        if (gSoundTickMode < 70) {
            count = 0x204CC0 / gSoundTickMode;
            gSoundTickActive++;
        } else count = 0x409980 / gSoundTickMode;
        break;
    }
    if (gSoundUsesRestart) {
        VSyncCallback(advanceSequences);
        return;
    }
    EnterCriticalSection();
    stopSoundCounter(timer);
    setSoundCounter(timer, count, 0x1000);
    for (i = 2000; --i >= 0;) {}
    for (i = 2000; --i >= 0;) {}
    startSoundCounter(timer);
    if (gSoundTimer == 0) {
        gPreviousTickHandler = InterruptCallback(0, 0);
        InterruptCallback(gSoundTimer, soundTick);
    } else if (!gSoundTickActive) {
        InterruptCallback(gSoundTimer, advanceSequences);
    } else {
        InterruptCallback(gSoundTimer, soundHalfTick);
    }
    ExitCriticalSection();
}
