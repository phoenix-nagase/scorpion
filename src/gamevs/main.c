#include "types.h"

extern void CdInit(void);
extern void EnterCriticalSection(void);
extern void ResetCallback(void);
extern void ResetGraph(int);
extern int SetVideoMode(int);
extern void SetGraphDebug(int);
extern void SsVabClose(int);
extern void StopCallback(void);
extern void closeSoundDriver(void);
extern void initVersusControls(void);
extern s32 selectVersusRound(void);
extern void runVersusRound(void);
extern void loadFlightResources(void);
extern void initFlightPads(void);
extern void disableCounterIrq(int);
extern void initDiscPlaylist(void *);
extern void initVersusSelections(void);
extern void stopPadState(void);
extern void stopSoundTick(void);
extern u8 gFlightPlaylist;
extern int *gDiscBase;
extern s16 gFlightSoundBank;

void main(void) {
    ResetCallback();
    gDiscBase = (void *)0x80010000;
    CdInit();
    initDiscPlaylist(&gFlightPlaylist);
#ifdef REGION_EUR
    SetVideoMode(1);
#endif
    ResetGraph(0);
    initVersusControls();
    loadFlightResources();
    SetGraphDebug(0);
    EnterCriticalSection();
    initFlightPads();
    initVersusSelections();
    while (selectVersusRound()) runVersusRound();
    {
        /* FAKE(asm): keep the state pointer live across the bank load. */
        register int *state __asm__("$3") = gDiscBase;
        int bank = gFlightSoundBank;
        state[0] = 4;
        state[112] = 4;
        SsVabClose(bank);
    }
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq(0xF2000001);
#ifdef REGION_EUR
    StopCallback();
    stopPadState();
    ResetGraph(0);
#else
    stopPadState();
    ResetGraph(0);
    StopCallback();
#endif
}
