#include "types.h"

extern void drawWarningTiles(int);
extern void updateSoundCue(int);
extern s32 gCueDisabled;
extern s32 gTrailFrame;

void drawTrailWarning(void) {

    if (gTrailFrame < 0x96) {
        if (gTrailFrame < 0x5A) {
            if (gTrailFrame == 0x1E) {
                updateSoundCue(0x23);
            }
            __asm__ volatile("# argument" ::: "$4"); /* FAKE(asm): keep the first call separate */
            drawWarningTiles(0);
            __asm__ volatile(""); /* FAKE(asm): preserve the return path */
            return;
        }

        if (gTrailFrame == 0x5A) {
            updateSoundCue(0x24);
            gCueDisabled = 2;
        }
        if (gTrailFrame == 0x95) {
            gCueDisabled = 0;
        }
        __asm__ volatile("# argument" ::: "$4"); /* FAKE(asm): load the tile after the branch */
        drawWarningTiles(1);
    }
}
