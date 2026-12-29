#include "stop_menu.h"
#include "scene.h"

extern TitleLine gStopLine, gStopBox;
extern SelectionOT gStopOT[];
extern int gStopBuffer, gStopMaxScanline;
extern void GsSortLine(TitleLine *, SelectionOT *, int);
extern void gsSortBox(TitleLine *, SelectionOT *, int);

void initStopLine(void) {
    gStopLine.attr = 0x40000000;
    gStopLine.r = 0;
    gStopLine.g = 0;
    gStopLine.b = 255;
    gStopLine.x0 = 0;
    gStopLine.y0 = 32;
    gStopLine.x1 = 319;
    gStopLine.y1 = 32;
}

void drawStopLine(int y) {
    if (y > gStopMaxScanline) gStopMaxScanline = y;
    if (y <= 240) {
        gStopLine.r = gStopLine.g = 0;
        gStopLine.b = 255;
    } else {
        gStopLine.r = (y >> 2) % 256;
        gStopLine.g = gStopLine.b = 0;
    }
    gStopLine.y0 = gStopLine.y1 = y % 256;
    GsSortLine(&gStopLine, &gStopOT[gStopBuffer], 0);
    gsSortBox(&gStopBox, &gStopOT[gStopBuffer], 0);
}

extern void printDebugFont(int, char *, ...);
extern int gStopWindows[], gStopDebug, gStopScanline, gStopDrawError, gStopTimer;
extern char gStopNumberFormat[], gStopScanFormat[], gStopMaxFormat[], gStopTimerFormat[];
extern int gStopCounter0, gStopCounter1, gStopCounter2, gStopCounter3, gStopCounter4, gStopTextureCounter;

#define PRINT printDebugFont
#define WINDOW gStopWindows[gStopBuffer]

void printStopStats(void) {
    if (gStopDebug) {
        PRINT(WINDOW, gStopNumberFormat, gStopCounter0);
        PRINT(WINDOW, gStopNumberFormat, gStopCounter1);
        PRINT(WINDOW, gStopNumberFormat, gStopCounter2);
        PRINT(WINDOW, gStopNumberFormat, gStopCounter3);
        PRINT(WINDOW, gStopNumberFormat, gStopCounter4);
        PRINT(WINDOW, gStopNumberFormat, gStopTextureCounter);
        PRINT(WINDOW, gStopScanFormat, gStopScanline / 240, gStopScanline % 240);
        PRINT(WINDOW, gStopMaxFormat, gStopMaxScanline / 240, gStopMaxScanline % 240);
        if (gStopDrawError) PRINT(WINDOW, gStopNumberFormat, gStopDrawError);
        else PRINT(WINDOW, gStopNumberFormat, gStopTimer);
        PRINT(WINDOW, gStopTimerFormat, gStopTimer / 60, gStopTimer / 6 % 10);
    }
}

extern int gStopSecondWindow; /* ALIAS: gStopWindows[1] */
extern int openDebugFont(int, int, int, int, int, int);
extern void loadDebugFont(int, int);

void initStopDebug(void) {
    gStopBox.attr = 0x40000000;
    gStopBox.x0 = 4;
    gStopBox.y0 = 8;
    gStopBox.x1 = 88;
    gStopBox.y1 = 80;
    gStopBox.r = 0;
    gStopBox.g = 64;
    gStopBox.b = 0;
    loadDebugFont(960, 0);
    gStopWindows[0] = openDebugFont(8, 8, 160, 120, 0, 255);
    gStopSecondWindow = openDebugFont(8, 248, 160, 120, 0, 255);
}
