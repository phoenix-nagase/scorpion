extern void func_80037E34(void), func_80027508(int);
extern int ResetGraph(int), bootPrintf(char *, ...);
extern char gStopExitText[];

void exitStop(void) {
    func_80037E34();
    ResetGraph(1);
    bootPrintf(gStopExitText);
    func_80027508(0);
}

void stopFrameHook(void) {
}

void stopUpdateHook(void) {
}
