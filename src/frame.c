#include "common.h"
#include "functions.h"
#include "variables.h"

void resetFrameCount(void) {
    gFrameCount = 0;
}

void waitFrame(void) {
    VSync(0);
    gFrameCount++;
}

void bootPreExecHook(void) {
}
