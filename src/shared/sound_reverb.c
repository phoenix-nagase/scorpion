extern int gReverbMask, gReverbMode, gReverbFeedback, gReverbDelay;
extern short gReverbLeft, gReverbRight;
extern int configureSoundDriver(int);
extern void applyReverb(int *);

int setReverbMode(short input) {
    int clear = 0;
    short mode = input;
    if (mode < 0) {
        clear = 1;
        mode = -mode;
    }
    if (mode >= 0 && mode < 10) {
        gReverbMask = 1;
        gReverbMode = clear ? (short)(mode | 0x100) : mode;
        if (!mode) configureSoundDriver(0);
        applyReverb(&gReverbMask);
        return mode;
    }
    return -1;
}

short getReverbMode(void) {
    return *(short *)&gReverbMode;
}

void setReverbDepth(short left, short right) {
    int *attr = &gReverbMask;
    *attr = 6;
    gReverbLeft = left * 32767 / 127;
    gReverbRight = right * 32767 / 127;
    applyReverb(attr);
}

void setReverbFeedback(short feedback) {
    int *attr = &gReverbMask;
    *attr = 16;
    gReverbFeedback = feedback;
    applyReverb(attr);
}

void setReverbDelay(short delay) {
    int *attr = &gReverbMask;
    *attr = 8;
    gReverbDelay = delay;
    applyReverb(attr);
}
