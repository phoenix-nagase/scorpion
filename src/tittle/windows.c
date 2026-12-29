extern int gTitleWindows, gTitleSecondWindow;
extern void loadDebugFont(int, int);
extern int openDebugFont(int, int, int, int, int, int);

void initTitleWindows(void) {
    loadDebugFont(640, 256);
    gTitleWindows = openDebugFont(8, 8, 160, 120, 0, 255);
    gTitleSecondWindow = openDebugFont(8, 488, 160, 120, 0, 255);
}
