#include "types.h"

typedef struct { int step[3]; } Steps;
typedef struct { int digit[8]; } Digits;
extern Steps gMemorySteps;
extern Digits gMemoryDigits;
extern char gMemoryWarning[], gMemoryCursor[];
extern u16 gMemoryModes[2], gMemoryRepeat[2];
extern unsigned gMemoryBases[2], gMemoryAddresses[2];
extern short gMemoryRows[2], gMemoryColumns[2];
u16 gMemoryPage;
extern volatile u16 gSelectionPadHeld[], gScorePortPressed[];
extern unsigned gSelectionFrames;
extern void drawMenuText(int, int, char *), drawMenuHex(int, int, unsigned, int);
extern void drawMemoryHeading(unsigned, int, int, int, int);
extern void drawMemoryRows(unsigned, int, int, int, int);

#define CURRENT gMemoryAddresses[gMemoryPage]
#define BASE gMemoryBases[gMemoryPage]
#define ROW gMemoryRows[gMemoryPage]
#define COL gMemoryColumns[gMemoryPage]
#define MODE gMemoryModes[gMemoryPage]
#define UP() \
    CURRENT -= 8; \
    if (--ROW < 0) { BASE -= 8; ROW = 0; }
#define DOWN() \
    CURRENT += 8; \
    if (++ROW >= 4) { BASE += 8; ROW = 3; }
#define CURSOR(i, y) drawMenuText(gMemoryColumns[i] * 16, (gMemoryRows[i] + y) * 16, gMemoryCursor)

void updateMemoryPanel(void) {
    Steps sizes = gMemorySteps;
    Digits offsets = gMemoryDigits;
    u16 input, held;
    if (gMemoryRepeat[0] > 20) {
        gMemoryRepeat[0] = 20;
        input = gMemoryRepeat[1];
    } else input = gScorePortPressed[1];
    held = gSelectionPadHeld[1];
    if (held == gMemoryRepeat[1]) gMemoryRepeat[0] += held != 0;
    else {
        gMemoryRepeat[0] = 0;
        gMemoryRepeat[1] = input;
    }
    if (input & 0x100) gMemoryPage = (gMemoryPage + 1) % 2;
    if (input & 4) gMemoryModes[0] = (gMemoryModes[0] + 1) % 3;
    if (input & 1) gMemoryModes[1] = (gMemoryModes[1] + 1) % 3;
    if (input & 8) { CURRENT -= 8; BASE -= 8; }
    if (input & 2) { CURRENT += 8; BASE += 8; }
    if (input & 0x1000) { UP(); }
    if (input & 0x4000) { DOWN(); }
    if (input & 0x10) {
        switch (COL) {
        case 0: UP(); break;
        case 8:
            CURRENT += sizes.step[MODE];
            BASE += sizes.step[MODE];
            break;
        default:
            CURRENT += offsets.digit[COL];
            BASE += offsets.digit[COL];
            break;
        }
    }
    if (input & 0x40) {
        switch (COL) {
        case 0: DOWN(); break;
        case 8:
            CURRENT -= sizes.step[MODE];
            BASE -= sizes.step[MODE];
            break;
        default:
            CURRENT -= offsets.digit[COL];
            BASE -= offsets.digit[COL];
            break;
        }
    }
    if (input & 0x8000) if (--COL < 0) COL = 0;
    if (input & 0x2000) if (++COL >= 9) COL = 8;
    if (BASE < 0x80000000 || BASE > 0x807fffe0) {
        drawMenuText(16, 208, gMemoryWarning);
        drawMenuHex(304, 208, CURRENT, 8);
        return;
    }
    if (!gMemoryPage) {
        if (gSelectionFrames & 1) CURSOR(0, 14);
        CURSOR(1, 20);
    } else {
        if (gSelectionFrames & 1) CURSOR(1, 20);
        CURSOR(0, 14);
    }
    drawMemoryHeading(gMemoryAddresses[0], gMemoryModes[0], 4, 16, 208);
    drawMemoryHeading(gMemoryAddresses[1], gMemoryModes[1], 4, 16, 304);
    drawMemoryRows(gMemoryBases[0], gMemoryModes[0], 4, 16, 224);
    drawMemoryRows(gMemoryBases[1], gMemoryModes[1], 4, 16, 320);
}
