#include "types.h"

extern void drawWarningTiles(int);
extern s32 gRoundResult;
extern s32 gRoundDelay;
extern u8 D_800DC004;
extern s32 gCueDisabled;

void drawRoundTiles(s32 player) {
    if (gRoundResult != 0) {
        if (gRoundResult == 3) {
            __asm__ volatile("# tile 4" ::: "$4"); /* FAKE(asm): keep tile arguments on their own paths */
            drawWarningTiles(4);
            __asm__ volatile("# end 4"); /* FAKE(asm): keep separate calls */
            return;
        }
        if (player == ((s32) gRoundResult >> 1)) {
            __asm__ volatile("# tile 3" ::: "$4"); /* FAKE(asm): keep tile arguments on their own paths */
            drawWarningTiles(3);
            __asm__ volatile("# end 3"); /* FAKE(asm): keep separate calls */
            return;
        }
        __asm__ volatile("# tile 2" ::: "$4"); /* FAKE(asm): keep tile arguments on their own paths */
        drawWarningTiles(2);
        __asm__ volatile("# end 2"); /* FAKE(asm): keep separate calls */
        return;
    }
    if (gCueDisabled != 0) {
        if (((*(int *)((char *)&D_800DC004 + 0x0)) == 4) || ((*(int *)((char *)&D_800DC004 + 0x3C8)) == 4)) {
            __asm__ volatile("# tile 0" ::: "$4"); /* FAKE(asm): keep tile arguments on their own paths */
            drawWarningTiles(0);
            gRoundDelay = 0x3C;
            return;
        }
        if (gRoundDelay < 0) {
            gCueDisabled = 0;
            return;
        }
        __asm__ volatile("# tile 1" ::: "$4"); /* FAKE(asm): keep tile arguments on their own paths */
        drawWarningTiles(1);
    }
}
