#include "types.h"

extern void CdInit(void);
extern void EnterCriticalSection(void);
extern void ResetCallback(void);
extern void ResetGraph(int);
extern void SetGraphDebug(int);
extern void SsVabClose(s16);
extern void StopCallback(void);
extern void applyMissionBonuses(void);
extern void awardCampaignUnlocks(void);
extern void closeSoundDriver(void);
extern void runMission(void);
extern void loadFlightResources(void);
extern void initFlightPads(void);
extern void disableCounterIrq(int);
extern void initDiscPlaylist(void *);
extern void restoreMissionConfig(void);
extern void saveMissionConfig(void);
extern void stopPadState(void);
extern void stopSoundTick(void);
#ifdef REGION_JPN
#define FLIGHT_LABEL_SIZE 14
#else
#define FLIGHT_LABEL_SIZE 9
#endif
typedef struct { char bytes[FLIGHT_LABEL_SIZE]; } Label;
extern Label gFlightLabel;
extern u8 gFlightPlaylist;
extern void *gDiscBase;
extern s16 gFlightBank;

extern int SetVideoMode(int);

void main(void) {
    Label label = gFlightLabel; /* FAKE(pad): preserve the unused label copy. */
    ResetCallback();
    gDiscBase = (void *)0x80010000;
    CdInit();
    initDiscPlaylist(&gFlightPlaylist);
#ifdef REGION_EUR
    SetVideoMode(1);
#endif
    ResetGraph(0);
    restoreMissionConfig();
    loadFlightResources();
    SetGraphDebug(0);
    EnterCriticalSection();
    initFlightPads();
    runMission();
    applyMissionBonuses();
    awardCampaignUnlocks();
    saveMissionConfig();
    SsVabClose(gFlightBank);
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq(0xF2000001);
#if defined(REGION_EUR) || defined(REGION_JPN)
    StopCallback();
#endif
    stopPadState();
    ResetGraph(3);
#if !defined(REGION_EUR) && !defined(REGION_JPN)
    StopCallback();
#endif
}
