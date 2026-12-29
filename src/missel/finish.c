typedef struct { int mode, rest[111], screen; } SelectionResult;
extern volatile SelectionResult *gSelectionState;
extern int gSelectionExitTimer;
extern unsigned char gSelectionBackdrop[];
extern short gSelectionNextMode, gSelectionNextScreen, gSelectionSequence;
extern void stopSequence(short), stopSelectionCd(void);

int finishSelection(void) {
    gSelectionBackdrop[0] = 0;
    gSelectionBackdrop[1] = 0;
    gSelectionBackdrop[2] = 0;
    if (gSelectionExitTimer++ >= 9) {
        gSelectionState->mode = gSelectionNextMode;
        gSelectionState->screen = gSelectionNextScreen;
        stopSequence(gSelectionSequence);
        stopSelectionCd();
        return 1;
    }
    return 0;
}
