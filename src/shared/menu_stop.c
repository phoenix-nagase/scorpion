#include "cd.h"

extern int gMenuCdCommand, gMenuCdIndex, gMenuCdStep;

void stopMenuTrack(void) {
    while (!CdControlB(9, 0, 0)) {}
    setDiscCallback(0);
    gMenuCdCommand = 0;
    gMenuCdIndex = 0;
    gMenuCdStep = 0;
}
