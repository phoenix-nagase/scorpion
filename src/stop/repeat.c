extern void readStopMenuPads(void);
extern int gStopPadRepeat, gStopPadPressed, gStopPadHeld;
extern unsigned gStopRepeatFrames;

int repeatStopPad(void) {
    readStopMenuPads();
    gStopPadRepeat = 0;
    if (gStopPadPressed) {
        gStopPadRepeat = gStopPadPressed;
        gStopRepeatFrames = 0;
    } else if (gStopPadHeld) {
        if (++gStopRepeatFrames >= 30 && (gStopRepeatFrames - 30) % 5 == 0)
            gStopPadRepeat = gStopPadHeld;
    }
    return 0;
}
