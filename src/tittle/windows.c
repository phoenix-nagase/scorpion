extern int gTitleWindows, gTitleSecondWindow;
extern void func_8003891C(int, int);
extern int func_800389C0(int, int, int, int, int, int);

void initTitleWindows(void) {
    func_8003891C(640, 256);
    gTitleWindows = func_800389C0(8, 8, 160, 120, 0, 255);
    gTitleSecondWindow = func_800389C0(8, 488, 160, 120, 0, 255);
}
