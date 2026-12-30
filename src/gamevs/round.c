#include "types.h"

extern void VSync(int);
extern void updateVersusFrame(void);
extern void initRoundScreen(void);
extern void initVersusWorld(void);
extern void initVersusFlight(int);
extern void initFlightHud(int); /* PROTO: the caller passes a slot that the HUD initializer ignores */
extern void initHudSprites(void);
extern void initTextBuffers(void);
extern void initView(void);
extern void resetSoundSlots(void);
extern void setSoundCounter(int, int, int);
extern void startSoundCounter(int);
extern void stopDiscTrack(void);
extern void stopSoundCues(void);
extern s32 gRoundResult;
extern s32 D_8007456C;
extern s32 D_80074588;
extern s32 gRoundDelay;
extern s32 D_800DBF3C;
extern u8 D_800DC004;
extern s32 D_800DC304;
extern u8 D_800DC3CC;
extern s32 D_800E63A4;
extern s32 gCueDisabled;
extern s32 gDiscState0;
extern s32 gDiscState1;
extern s32 gTintCounter;
extern s32 gViewMode;

s32 runVersusRound(void) {
    int before, health;
    setSoundCounter(0xF2000001, 0x7FFF, 0x1000);
    startSoundCounter(0xF2000001);
    D_800E63A4 = 0;
    D_8007456C = 0;
    D_80074588 = 0;
    gRoundResult = 0;
    gTintCounter = 0;
    gCueDisabled = 1;
    initRoundScreen();
    initVersusWorld();
    initView();
    resetSoundSlots();
    initHudSprites();
    initVersusFlight(0);
    initVersusFlight(1);
    initFlightHud(0);
    initTextBuffers();
    gDiscState0 = 2;
    gDiscState1 = 0;
    for (;;) {
        updateVersusFrame();
        if ((*(int *)((char *)&D_800DC004 + 0x0)) == 8) {
            gRoundResult = 1;
            (*(int *)((char *)&D_800DC004 + 0x3C8)) = 0xA;
        } else if ((*(int *)((char *)&D_800DC3CC + 0x0)) == 8) {
            gRoundResult = 2;
            (*(int *)((char *)&D_800DC3CC - 0x3C8)) = 0xA;
        } else {
            continue;
        }
        break;
    }
    gDiscState0 = 8;
    gViewMode = 3;
    gRoundDelay = 0x78;
    do {
        health = D_800DBF3C;
        before = gRoundResult;
        if (health <= 0) {
            gRoundResult |= 1;
        }
        if (D_800DC304 <= 0) {
            gRoundResult |= 2;
        }
        if (before != gRoundResult) {
            gRoundDelay += 0x5A;
        }
        gCueDisabled = 1;
        updateVersusFrame();
    } while (gRoundDelay != 0);
    stopSoundCues();
    VSync(0);
    stopDiscTrack();
    return 0;
}
