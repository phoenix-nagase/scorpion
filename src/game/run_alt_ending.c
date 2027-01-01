extern int gCampaignStage, gEndingTimer, gEndingStep, gViewMode;
extern void updateMissionFrame(void), drawAltEnding(void), drawEndingText(int);
extern void clearTransientObjects(void), presentMissionFrame(void), fadeFlightVolume(void);

void runAltEnding(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int index __asm__("$16");
    register int mode __asm__("$17");
    register int step __asm__("$18");
    register int stage __asm__("$3");

    stage = gCampaignStage;
    __asm__("" : : "r"(stage) : "$2", "$17", "$18", "$31"); /* FAKE(asm): preserve load and argument order */
    switch (stage) {
    case 1: index = 0; break;
    case 7: index = 4; break;
    case 10: index = 2; break;
    case 12: index = 1; break;
    default: index = 4;
    }
    step = 20;
    mode = 8;
    do {
        updateMissionFrame();
        drawAltEnding();
#ifdef REGION_JPN
        clearTransientObjects();
        presentMissionFrame();
        drawEndingText(index);
#else
        drawEndingText(index);
        clearTransientObjects();
        presentMissionFrame();
#endif
        if (!gEndingTimer && gEndingStep == step) gViewMode = mode;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        if (gViewMode == mode) fadeFlightVolume();
    } while (gEndingStep < 33);
}
