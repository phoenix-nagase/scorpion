extern void stopPadState(void), biosExit(int);
extern int ResetGraph(int), bootPrintf(char *, ...);
extern char gStopExitText[];

void exitStop(void) {
    stopPadState();
    ResetGraph(1);
    bootPrintf(gStopExitText);
    biosExit(0);
}

void stopFrameHook(void) {
}

void stopUpdateHook(void) {
}
