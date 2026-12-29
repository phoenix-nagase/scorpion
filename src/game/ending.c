#include "types.h"

extern void drawGlyphQueue(void);
extern void drawWarningTiles(int);
extern void drawEndingStep(s32, int);
extern void resetMissionObjects(void);
extern s32 gEndingTimer;
extern s32 gEndingStep;
extern u8 D_800EEAF4;
extern s32 gDiscState0;
extern s32 gDiscState1;
extern s32 gDiscState2;
extern s32 gTargetView;

void drawMissionEnding(void) {
    int timer;

    gTargetView = 2;
    if ((gDiscState2 == 0) && (gDiscState1 == 0)) {
        gDiscState1 = 0x16;
        gDiscState0 = 1;
    }
    if (((*(int *)((char *)&D_800EEAF4 + 0x0)) != 0xA) || ((*(int *)((char *)&D_800EEAF4 + 0x8)) < 0x96) || ((*(int *)((char *)&D_800EEAF4 - 0xC0)) > 0x03000000)) {
        drawWarningTiles(2);
        return;
    }
    if (gEndingTimer == 0 && gEndingStep == 0) resetMissionObjects();
    timer = gEndingTimer++;
    __asm__("" : : "m"(gEndingTimer)); /* FAKE(asm): update counter before comparing */
    if (timer >= 11) {
        gEndingTimer = 0;
        gEndingStep += 1;
    }
    if (gEndingStep < 0x14) {
        drawEndingStep(gEndingStep + 1, 0);
        drawGlyphQueue();
    }
}
