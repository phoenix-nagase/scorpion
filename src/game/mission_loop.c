#include "types.h"

extern void SetDispMask(int);
extern void VSync(int);
extern void countDestroyedTargets(void);
extern void countInitialTargets(void);
extern void updateMissionFrame(void);
extern void presentMissionFrame(void);
extern void drawPauseFrame(void);
extern void drawTrailWarning(void);
extern void runWarningLoop(void);
extern void runEndingLoop(void);
extern void runAltEnding(void);
extern void runEndingFade(void);
extern s32 checkMissionCompletion(void);
extern s32 checkMissionFailure(void);
extern void muteFlight(void);
extern void restoreFlightVolume(void);
extern void initEndingText(void);
extern void initMissionScreen(void);
extern void initHorizonPolys(void);
extern void initWingman(void);
extern void initMissionWorld(void);
extern void initPilotLimits(void);
extern void startEngineVoice(void);
extern void findWingman(void);
extern void initGridModelFlags(void);
extern void initFlightDynamics(void *);
extern void showMissionTransition(void);
extern void initFlightHud(void);
extern void initGlyphQueue(void);
extern void initHudSprites(void);
extern void initTextBuffers(void);
extern void initView(void);
extern void resetSoundSlots(void);
extern void setSoundCounter(int, int, int);
extern void startSoundCounter(int);
extern void stopDiscTrack(void);
extern void stopSoundCues(void);
extern s32 gPauseDelay;
extern s32 D_8008F864;
extern s32 gPauseTime;
extern s32 gWarningTimer;
extern s32 gEndingTimer;
extern s32 D_80093ED8;
extern s32 D_80093EE0;
extern s32 gEndingStep;
extern s32 D_8009F344;
extern s32 D_800A31EC;
extern u8 D_800EEAF4;
extern s32 D_800F9074;
extern s32 gCampaignStage;
extern s32 gCueDisabled;
extern s32 gDiscState0;
extern s32 gDiscState1;
extern s32 gMissionField138;
extern s32 gMissionField13C;
extern s32 gMissionField150;
extern s32 gMissionMode;
extern unsigned char gPlayerFlights;
extern s32 gPressedButtons;
extern s32 gTrailFrame;
extern s32 gViewMode;

s32 runMission(void) {
    register int mode __asm__("$2"); /* FAKE(asm): load mode before disabling cues. */

    setSoundCounter(0xF2000001, 0x7FFF, 0x1000);
    startSoundCounter(0xF2000001);
    D_800F9074 = 0;
    D_8008F864 = 0;
    D_80093EE0 = 0;
    D_80093ED8 = 0;
    gEndingTimer = 0;
    gEndingStep = 0;
    gMissionMode = 0;
    gPauseTime = 0;
    gViewMode = 0;
    D_800A31EC = 0;
    gTrailFrame = 0;
    gCueDisabled = 1;
    initMissionScreen();
    initHorizonPolys();
    initMissionWorld();
    SetDispMask(1);
    initView();
    resetSoundSlots();
    startEngineVoice();
    findWingman();
    initHudSprites();
    initFlightDynamics(&gPlayerFlights);
    initWingman();
    initPilotLimits();
    initFlightHud();
    initGridModelFlags();
    countInitialTargets();
    initTextBuffers();
    gDiscState1 = gCampaignStage;
    gDiscState0 = 2;
    for (;;) {
        if ((gCueDisabled != 1) && (gPressedButtons & 0x800)) {
            if (gPauseTime != 0) {
                if (gPauseTime >= 0x1F) {
                    gPauseTime = 0;
                    restoreFlightVolume();
                }
            } else {
                gPauseTime = 1;
                gPauseDelay = 0;
                muteFlight();
            }
        }
        if (gPauseTime == 0) {
            updateMissionFrame();
            drawTrailWarning();
            presentMissionFrame();
            gMissionField138 += 1;
        } else {
            drawPauseFrame();
        }
        if (checkMissionCompletion()) {
            gViewMode = 4;
            gMissionMode = 2;
            *(int *)&D_800EEAF4 = 10;
            *(int *)(&D_800EEAF4 + 8) = 0;
            break;
        }
        if (checkMissionFailure()) {
            gViewMode = 4;
            gMissionMode = 3;
            *(int *)&D_800EEAF4 = 10;
            *(int *)(&D_800EEAF4 + 8) = 0;
            break;
        }
        if (*(int *)&D_800EEAF4 == 8) {
            gViewMode = 3;
            gMissionMode = 1;
            break;
        }
    }
    gDiscState0 = 8;
    mode = gMissionMode;
    gCueDisabled = 1;
    if (mode == 1) {
        if (gMissionField150 < 2) {
            gWarningTimer = 0xF0;
        } else {
            gWarningTimer = 0x1C2;
        }
    } else {
        gWarningTimer = 0;
    }
    countDestroyedTargets();
    initGlyphQueue();
#ifndef REGION_JPN
    initEndingText();
#endif
    switch (gMissionMode) {
    case 1:
        runWarningLoop();
        if (gMissionField150 < 2) {
            showMissionTransition();
        }
        break;
    case 2:
        if (gCampaignStage != 0x13) {
            runEndingLoop();
        } else {
            runEndingFade();
        }
        gMissionField13C += D_8009F344;
        break;
    case 3:
        runAltEnding();
        gMissionField13C += D_8009F344;
        break;
    }
    if (gMissionField13C < 0) {
        gMissionField13C = 0;
    }
    stopSoundCues();
    VSync(0);
    stopDiscTrack();
    return 0;
}
