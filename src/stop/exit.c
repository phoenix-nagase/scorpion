extern void stopPadState(void), func_80027508(int);
extern int ResetGraph(int), bootPrintf(char *, ...);
extern char gStopExitText[];

void exitStop(void) {
    stopPadState();
    ResetGraph(1);
    bootPrintf(gStopExitText);
    func_80027508(0);
}

void stopFrameHook(void) {
}

void stopUpdateHook(void) {
}
