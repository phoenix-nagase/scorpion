#include "types.h"

extern void clearTransientObjects(void);
extern void updateMissionFrame(void);
extern void presentMissionFrame(void);
extern void drawEndingFade(void);
extern void fadeFlightVolume(void);
extern void gsSortBox(void *, s32, int);
extern s32 gEndingStep;
extern u8 gFadeRed;
extern u8 gFadeGreen;
extern s32 gGlyphOrderTable;

void runEndingFade(void) {
    u8 shade;
    u8 *p = &gFadeGreen;
    int table;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): hold green as the base */

    for (;;) {
        updateMissionFrame();
        drawEndingFade();
        clearTransientObjects();
        if (gEndingStep >= 0x33) {
            fadeFlightVolume();
            shade = p[-1] + 2;
            p[-1] = shade;
            p[1] = shade;
            p[0] = shade;
            table = gGlyphOrderTable;
            __asm__("" : "=r"(table) : "0"(table)); /* FAKE(asm): fetch the table before computing the box address */
            gsSortBox(p - 13, table, 1);
        }
        if (gFadeRed >= 251) break;
        presentMissionFrame();
    }
}
