#include "types.h"

extern void drawWarningTiles(int);
extern void drawEndingText(int);
extern void resetMissionObjects(void);
extern s32 gEndingTimer;
extern s32 gEndingStep;
extern u8 D_800EEAF4;
extern s32 gDiscState0;
extern s32 gDiscState1;
extern s32 gDiscState2;
extern s32 gTargetView;

void drawEndingFade(void) {
    int timer;

    register int mode __asm__("$3"); /* FAKE(asm): preserve the state register */
    __asm__ volatile("# frame" ::: "memory"); /* FAKE(asm): save the return address before loading the mode */
    mode = *(int *)&D_800EEAF4;
    __asm__("" : "=r"(mode) : "0"(mode)); /* FAKE(asm): force the load before changing the view */
    gTargetView = 2;
    if ((mode != 0xA) || ((*(int *)((char *)&D_800EEAF4 + 0x8)) < 0x96) || ((*(int *)((char *)&D_800EEAF4 - 0xC0)) > 0x03000000)) {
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
    if ((gDiscState2 == 0) && (gDiscState1 == 0)) {
        gDiscState1 = 0x17;
        gDiscState0 = 1;
    }
    drawWarningTiles(2);
    drawEndingText(5);
}
