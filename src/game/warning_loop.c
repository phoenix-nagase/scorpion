#include "types.h"

extern void updateMissionFrame(void);
extern void presentMissionFrame(void);
extern void drawMissionWarning(void);
extern s32 gWarningTimer;

void runWarningLoop(void) {
    if (gWarningTimer != 0) {
        do {
            updateMissionFrame();
            drawMissionWarning();
            presentMissionFrame();
        } while (gWarningTimer != 0);
    }
}
