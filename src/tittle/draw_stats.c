#include "types.h"

extern int gTitleDebugPage, gTitleCounter, gTitleStat0, gTitleStat1, gTitleStat2, gTitleStat3, gTitleStat4;
extern int gTitleScanline, gTitleMaxScanline, gMenuScriptError, gTitleTimer;
extern char gTitleScanSeparator[], gTitleTimerSeparator[];
extern short drawMenuDecimal(int, int, int, u16, u16);
extern short func_80032EC0(short, short, int, u16);
extern short func_80032BF8(short, short, const char *);
extern void drawTitleFont(void);

void drawTitleStats(void) {
    int x = 16;
    int y = 16;
    if (!gTitleDebugPage) {
        drawMenuDecimal((short)x, (short)y, gTitleCounter, 8, 2);
        y += 16;
        drawMenuDecimal((short)x, (short)y, gTitleStat0, 8, 2);
        y += 16;
        drawMenuDecimal((short)x, (short)y, gTitleStat1, 8, 2);
        y += 16;
        drawMenuDecimal((short)x, (short)y, gTitleStat2, 8, 2);
        y += 16;
        drawMenuDecimal((short)x, (short)y, gTitleStat3, 8, 2);
        y += 16;
        drawMenuDecimal((short)x, (short)y, gTitleStat4, 8, 2);
        y += 16;
    } else {
        x += 16;
        func_80032EC0(x, y, gTitleCounter, 8);
        y += 16;
        func_80032EC0(x, y, gTitleStat0, 8);
        y += 16;
        func_80032EC0(x, y, gTitleStat1, 8);
        y += 16;
        func_80032EC0(x, y, gTitleStat2, 8);
        y += 16;
        func_80032EC0(x, y, gTitleStat3, 8);
        y += 16;
        func_80032EC0(x, y, gTitleStat4, 8);
        y += 16;
        x = 16;
    }
    x += 48;
    drawMenuDecimal((short)x, (short)y, gTitleScanline / 221 % 100, 2, 0);
    x += 32;
    func_80032BF8(x, y, gTitleScanSeparator);
    x += 16;
    drawMenuDecimal((short)x, (short)y, gTitleScanline % 221 % 1000, 3, 1);
    y += 16;
    x = 64;
    drawMenuDecimal((short)x, (short)y, gTitleMaxScanline / 221 % 100, 2, 0);
    x += 32;
    func_80032BF8(x, y, gTitleScanSeparator);
    x += 16;
    drawMenuDecimal((short)x, (short)y, gTitleMaxScanline % 221 % 1000, 3, 1);
    y += 16;
    x = 32;
    if (gMenuScriptError) drawMenuDecimal((short)x, (short)y, gMenuScriptError, 8, 0);
    else drawMenuDecimal((short)x, (short)y, gTitleTimer, 8, 0);
    y += 16;
    x = 16;
    drawMenuDecimal((short)x, (short)y, gTitleTimer / 3600, 4, 0);
    x += 64;
    func_80032BF8(x, y, gTitleTimerSeparator);
    x += 16;
    drawMenuDecimal((short)x, (short)y, gTitleTimer / 60 % 60, 2, 1);
    x += 32;
    func_80032BF8(x, y, gTitleTimerSeparator);
    x += 16;
    drawMenuDecimal((short)x, (short)y, gTitleTimer / 6 % 10, 1, 0);
    drawTitleFont();
}
