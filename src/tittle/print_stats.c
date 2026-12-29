extern void printDebugFont(int, char *, ...);
extern int gTitleBuffer, gTitleMaxScanline, gTitleWindows[], gTitleDebug, gTitleScanline, gMenuScriptError, gTitleTimer;
extern char gTitleNumberFormat[], gTitleScanFormat[], gTitleMaxFormat[], gTitleTimerFormat[];
extern int gTitleCounter, gTitleStat0, gTitleStat1, gTitleStat2, gTitleStat3, gTitleStat4;

#define PRINT printDebugFont
#define WINDOW gTitleWindows[gTitleBuffer]

void printTitleStats(void) {
    if (gTitleDebug) {
        PRINT(WINDOW, gTitleNumberFormat, gTitleCounter);
        PRINT(WINDOW, gTitleNumberFormat, gTitleStat0);
        PRINT(WINDOW, gTitleNumberFormat, gTitleStat1);
        PRINT(WINDOW, gTitleNumberFormat, gTitleStat2);
        PRINT(WINDOW, gTitleNumberFormat, gTitleStat3);
        PRINT(WINDOW, gTitleNumberFormat, gTitleStat4);
        PRINT(WINDOW, gTitleScanFormat, gTitleScanline / 221, gTitleScanline % 221);
        PRINT(WINDOW, gTitleMaxFormat, gTitleMaxScanline / 221, gTitleMaxScanline % 221);
        if (gMenuScriptError) PRINT(WINDOW, gTitleNumberFormat, gMenuScriptError);
        else PRINT(WINDOW, gTitleNumberFormat, gTitleTimer);
        PRINT(WINDOW, gTitleTimerFormat, gTitleTimer / 60, gTitleTimer / 6 % 10);
    }
}
