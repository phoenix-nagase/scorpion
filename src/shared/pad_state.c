extern int gPadMode, gPadState;
extern void ResetCallback(void), ChangeClearPAD(int), biosReadPad(void);
extern int biosInitPad(int, int *);

int initPadState(int mode) {
    int result;
    gPadMode = mode;
    gPadState = -1;
    ResetCallback();
    result = biosInitPad(0x20000001, &gPadState);
    ChangeClearPAD(0);
    return result;
}

unsigned readPadState(void) {
    biosReadPad();
    return ~gPadState;
}

extern void biosStopPad(void);

void stopPadState(void) {
    biosStopPad();
}
