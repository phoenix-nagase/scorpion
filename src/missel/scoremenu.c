#include "types.h"

extern void setLoaderSpuMode(int);
extern void playSelectionSound(int, int);
#define SOUND(n) do { setLoaderSpuMode(0); playSelectionSound((n), 0); } while (0)

extern volatile u16 gScorePortPressed[];
int gScoreConfirmationChoice, gScoreConfirmation;
extern const char gScoreYesLabel[], gScoreNoLabel[], gScoreCursor[];
extern void drawMenuText(int, int, const char *);

int updateScoreConfirmation(void) {
    if (gScorePortPressed[0] & 0x1000) {
        SOUND(0);
        gScoreConfirmationChoice--;
    }
    if (gScorePortPressed[0] & 0x4000) {
        SOUND(0);
        gScoreConfirmationChoice++;
    }
    if (gScoreConfirmationChoice < 0) gScoreConfirmationChoice = 0;
    if (gScoreConfirmationChoice > 1) gScoreConfirmationChoice = 1;
    if (gScorePortPressed[0] & 0x820) {
        SOUND(4);
        gScoreConfirmation = gScoreConfirmationChoice + 1;
        gScoreConfirmationChoice = 1;
        return gScoreConfirmation;
    }
    drawMenuText(256, 300, gScoreYesLabel);
    drawMenuText(256, 332, gScoreNoLabel);
    if (gScoreConfirmationChoice) drawMenuText(256, 332, gScoreCursor);
    else drawMenuText(256, 300, gScoreCursor);
    return 0;
}

extern volatile u8 gScorePadType[];
int gScoreSlot, gScoreCount, gScoreSaveState;
extern const char gScoreLoadLabel[], gScoreExitLabel[], gScorePadHint2[], gScorePadHint3[], gScorePadHint4[];
extern const char gScoreActionLabel[], gScoreSeparator[], gScoreSaveLabel[], gScoreTimeHeader[], gScorePrefix[];

extern void setSelectionFont(int, int, int, int, int, int, int, int, int, u8);
extern short drawSelectionString(int, int, const char *);
extern short drawSelectionDecimal(int, int, int, int, int);
extern void drawScoreEntry(int, int, int);
extern void drawScoreTable(int, int);

int updateScoreLoad(void) {
    if (gScorePortPressed[0] & 0x1000) {
        SOUND(0);
        gScoreSlot--;
    }
    if (gScorePortPressed[0] & 0x4000) {
        SOUND(0);
        gScoreSlot++;
    }
    if (gScoreSlot < -1) gScoreSlot = gScoreCount - 1;
    if (gScoreSlot >= gScoreCount) gScoreSlot = -1;
    if (gScorePortPressed[0] & 0x820) {
        if (gScoreSlot == -1) SOUND(4);
        else SOUND(1);
        return 1;
    }
    if (gScorePortPressed[0] & 0x50) {
        SOUND(4);
        gScoreSlot = -1;
        return 1;
    }
    setSelectionFont(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    drawSelectionString(-272, -192, gScoreLoadLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreSlot != -1) {
        drawScoreEntry(gScoreCount, gScoreSlot, 220);
        setSelectionFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        setSelectionFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    drawSelectionString(192, 160, gScoreExitLabel);
    if (gScorePadType[0] == 0x23) {
        setSelectionFont(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        drawSelectionString(-256, 160, gScoreTimeHeader);
        drawSelectionString(-80, 160, gScorePadHint2);
    }
    if (gScorePadType[0] == 0x41) {
        setSelectionFont(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        drawSelectionString(-256, 160, gScorePadHint3);
        drawSelectionString(-80, 160, gScorePadHint4);
    }
    setSelectionFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    drawSelectionString(-176, 160, gScoreLoadLabel + 8); /* ALIAS: exit label follows the load label */
    drawSelectionString(0, 160, gScoreActionLabel);
    setSelectionFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    drawSelectionString(-224, 160, gScoreSeparator);
    drawSelectionString(-48, 160, gScoreSeparator);
    return 0;
}

int updateScoreSave(void) {
    u8 color;

    switch (gScoreSaveState) {
    case 0:
        if (gScorePortPressed[0] & 0x1000) {
            SOUND(0);
            gScoreSlot--;
        }
        if (gScorePortPressed[0] & 0x4000) {
            SOUND(0);
            gScoreSlot++;
        }
        if (gScoreSlot < -1) {
            if (gScoreCount < 8) gScoreSlot = gScoreCount;
            else gScoreSlot = 7;
        }
        if (gScoreSlot > gScoreCount || gScoreSlot >= 8) gScoreSlot = -1;
        if (gScoreSlot != -1 && gScoreSlot < 8 && gScoreSlot != gScoreCount) {
            drawScoreEntry(gScoreCount, gScoreSlot, 220);
        }
        if (gScorePortPressed[0] & 0x50) {
            SOUND(4);
            gScoreSlot = -1;
            return 1;
        }
        if (gScorePortPressed[0] & 0x820) {
            if (gScoreSlot == -1) SOUND(4);
            else SOUND(0);
            if (gScoreSlot >= gScoreCount || gScoreSlot < 0) return 1;
            gScoreSaveState++;
        }
        break;
    case 1:
        if (gScorePortPressed[0] & 0x820) {
            gScoreSaveState = 0;
            SOUND(1);
            return 1;
        }
        if (gScorePortPressed[0] & 0x50) {
            gScoreSaveState = 0;
            SOUND(4);
        }
        setSelectionFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 220);
        drawSelectionString(-272, gScoreSlot * 32 - 128, gScorePrefix);
        setSelectionFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 220);
        drawSelectionDecimal(-208, gScoreSlot * 32 - 128, gScoreSlot + 1, 1, 0);
        setSelectionFont(10, 64, 32, 96, 16, 0, 480, 8192, 0, 220);
        drawSelectionString(-176, gScoreSlot * 32 - 128, gScorePadHint3);
        break;
    }
    setSelectionFont(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    drawSelectionString(-272, -192, gScoreSaveLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreCount < 8) {
        color = 110;
        if (gScoreSlot == gScoreCount) color = 220;
        setSelectionFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, color);
        drawSelectionString(-272, gScoreCount * 32 - 128, gScorePrefix);
        setSelectionFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, color);
        drawSelectionDecimal(-208, gScoreCount * 32 - 128, gScoreCount + 1, 1, 0);
        setSelectionFont(10, 192, 0, 32, 16, 0, 480, 8192, 0, color);
        drawSelectionString(-176, gScoreCount * 32 - 128, gScorePadHint3);
    }
    if (gScoreSlot != -1 && gScoreSlot < 8) {
        setSelectionFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        setSelectionFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    drawSelectionString(192, 160, gScoreExitLabel);
    if (gScorePadType[0] == 0x23) {
        setSelectionFont(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        drawSelectionString(-256, 160, gScoreTimeHeader);
        drawSelectionString(-80, 160, gScorePadHint2);
    }
    if (gScorePadType[0] == 0x41) {
        setSelectionFont(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        drawSelectionString(-256, 160, gScorePadHint3);
        drawSelectionString(-80, 160, gScorePadHint4);
    }
    setSelectionFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    drawSelectionString(-176, 160, gScoreLoadLabel + 8); /* ALIAS: exit label follows the load label */
    drawSelectionString(0, 160, gScoreActionLabel);
    setSelectionFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    drawSelectionString(-224, 160, gScoreSeparator);
    drawSelectionString(-48, 160, gScoreSeparator);
    return 0;
}
