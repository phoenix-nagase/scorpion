#include "types.h"

extern void clearTransientObjects(void);
extern void updateMissionFrame(void);
extern void presentMissionFrame(void);
extern void drawMissionEnding(void);
extern void fadeFlightVolume(void);
extern void drawEndingText(int);
extern void updateSoundCue(int);
extern s32 gWarningTimer;
extern s32 gEndingTimer;
extern s32 gEndingStep;
extern s32 gCampaignStage;
extern s32 gViewMode;

void runEndingLoop(void) {
    int stop = 0;
    do {
        updateMissionFrame();
        drawMissionEnding();
#ifdef REGION_JPN
        clearTransientObjects();
        presentMissionFrame();
#endif
        if (gCampaignStage == 0xA) {
            drawEndingText(3);
        } else if (gWarningTimer == -0x3C) {
            updateSoundCue(0x25);
        }
#ifndef REGION_JPN
        clearTransientObjects();
        presentMissionFrame();
#endif
        if ((gEndingTimer == 0) && (gEndingStep == 0x14)) {
            gViewMode = 7;
        }
        if (gViewMode == 8) {
            fadeFlightVolume();
        }
    } while (gEndingStep < 51 && !stop);
}
