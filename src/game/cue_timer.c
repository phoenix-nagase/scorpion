extern int gCueTimer, gCueState, gCurrentCue;

void tickCueTimer(void) {
    if (--gCueTimer == 0) {
        gCueState = 0;
        gCurrentCue = 0;
    }
}
