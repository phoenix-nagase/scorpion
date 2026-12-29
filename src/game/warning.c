#include "types.h"

extern void drawWarningTiles(int);
extern s32 gWarningTimer;
extern s32 gDiscState0;
extern s32 gDiscState1;
extern s32 gMissionField150;

void drawMissionWarning(void) {
    drawWarningTiles(3);
    if (gMissionField150 < 2) {
        if (gWarningTimer == 90) {
            gDiscState1 = 20;
            gDiscState0 = 1;
        }
    } else if (gWarningTimer == 300) {
        gDiscState1 = 21;
        gDiscState0 = 1;
    }
}
