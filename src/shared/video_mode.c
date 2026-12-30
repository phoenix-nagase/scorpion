extern int gVideoMode;

int SetVideoMode(int mode) {
    int previous = gVideoMode;
    gVideoMode = mode;
    return previous;
}

int GetVideoMode(void) {
    return gVideoMode;
}
