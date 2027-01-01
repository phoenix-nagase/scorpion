extern void EnterCriticalSection(void), ExitCriticalSection(void);
extern void VSyncCallback(void (*)(void)), advanceSequences(void);
extern void stopSoundCounter(unsigned), setSoundCounter(unsigned, unsigned short, int), startSoundCounter(unsigned);
extern int gSoundTickMode, gSoundUsesRestart, gSoundTickLocked;
extern int gSoundEvent, gSoundTickCounter;
extern int openTimerEvent(unsigned, int, int, void (*)(void));
extern void enableTimerEvent(int);

#define START_TIMER(timer, count) \
    EnterCriticalSection(); \
    stopSoundCounter(timer); \
    setSoundCounter(timer, count, 0x1000); \
    for (i = 2000; --i >= 0;) {} \
    for (i = 2000; --i >= 0;) {} \
    startSoundCounter(timer); \
    gSoundEvent = openTimerEvent(timer, 2, 0x1000, advanceSequences); \
    enableTimerEvent(gSoundEvent); \
    gSoundTickCounter++; \
    ExitCriticalSection()

void initializeSound(int mode) {
    int i;
    unsigned timer;
    unsigned short count;
    for (i = 1000; --i >= 0;) {}
    switch (gSoundTickMode) {
    case 1:
        if (!mode) {
            VSyncCallback(advanceSequences);
            gSoundUsesRestart++;
        } else {
            START_TIMER(0xF2000003, 1);
        }
        break;
    case 3:
        START_TIMER(0xF2000002, 0x89D0);
        break;
    case 2:
        START_TIMER(0xF2000002, 0x44E8);
        break;
    case 0:
        return;
    default:
        if (gSoundTickLocked) return;
        if (gSoundTickMode < 70) {
            count = 0x3D86 / gSoundTickMode;
            timer = 0xF2000001;
        } else {
            count = 0x409980 / gSoundTickMode;
            timer = 0xF2000002;
        }
        START_TIMER(timer, count);
        break;
    }
}
