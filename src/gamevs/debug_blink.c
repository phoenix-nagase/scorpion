extern void copyDebugButtons(void);
extern int gDebugBlink;

void updateDebugButtons(void) {
    copyDebugButtons();
    gDebugBlink = !gDebugBlink;
}
