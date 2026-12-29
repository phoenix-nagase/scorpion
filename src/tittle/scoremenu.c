#include "title_nav.h"

extern u16 gTitlePortPressed[];
extern volatile u8 gScorePadType;
extern TitleSound gScoreMoveSound, gScoreConfirmSound, gScoreOverwriteSound, gScoreCancelSound;
extern int gScoreSlot, gScoreCount, gScoreSaveState;
extern const char gScoreLoadLabel[], gScoreExitLabel[], gScorePadHint2[], gScorePadHint3[], gScorePadHint4[];
extern const char gScoreActionLabel[], gScoreSeparator[], gScoreSaveLabel[], gScoreTimeHeader[], gScorePrefix[];

extern void setTitleFont(int, short, short, short, short, short, short, short, int, u8);
extern u16 drawTitleString(int, int, const char *);
extern short drawTitleNumber(int, int, int, u16, u16);
extern void drawScoreEntry(int, int, int);
extern void drawScoreTable(int, int);

#define SOUND(s) func_8004B2A8((s).a, (s).b, 127, 127)

int updateScoreLoad(void) {
    if (gMenuPadPressed & 0x1000) {
        SOUND(gScoreMoveSound);
        gScoreSlot--;
    }
    if (gMenuPadPressed & 0x4000) {
        SOUND(gScoreMoveSound);
        gScoreSlot++;
    }
    if (gScoreSlot < -1) gScoreSlot = gScoreCount - 1;
    if (gScoreSlot >= gScoreCount) gScoreSlot = -1;
    if (gTitlePortPressed[0] & 0x820) {
        if (gScoreSlot == -1) SOUND(gScoreCancelSound);
        else SOUND(gScoreConfirmSound);
        return 1;
    }
    if (gTitlePortPressed[0] & 0x50) {
        SOUND(gScoreCancelSound);
        gScoreSlot = -1;
        return 1;
    }
    setTitleFont(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    drawTitleString(48, 48, gScoreLoadLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreSlot != -1) {
        drawScoreEntry(gScoreCount, gScoreSlot, 220);
        setTitleFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        setTitleFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    drawTitleString(512, 400, gScoreExitLabel);
    if (gScorePadType == 0x23) {
        setTitleFont(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        drawTitleString(64, 400, gScoreTimeHeader);
        drawTitleString(240, 400, gScorePadHint2);
    }
    if (gScorePadType == 0x41) {
        setTitleFont(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        drawTitleString(64, 400, gScorePadHint3);
        drawTitleString(240, 400, gScorePadHint4);
    }
    setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    drawTitleString(144, 400, gScoreExitLabel);
    drawTitleString(320, 400, gScoreActionLabel);
    setTitleFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    drawTitleString(96, 400, gScoreSeparator);
    drawTitleString(272, 400, gScoreSeparator);
    return 0;
}

int updateScoreSave(void) {
    u8 color;

    switch (gScoreSaveState) {
    case 0:
        if (gTitlePortPressed[0] & 0x1000) {
            SOUND(gScoreMoveSound);
            gScoreSlot--;
        }
        if (gTitlePortPressed[0] & 0x4000) {
            SOUND(gScoreMoveSound);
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
        if (gTitlePortPressed[0] & 0x50) {
            SOUND(gScoreCancelSound);
            gScoreSlot = -1;
            return 1;
        }
        if (gTitlePortPressed[0] & 0x820) {
            if (gScoreSlot == -1) SOUND(gScoreCancelSound);
            else SOUND(gScoreOverwriteSound);
            if (gScoreSlot >= gScoreCount || gScoreSlot < 0) return 1;
            gScoreSaveState++;
        }
        break;
    case 1:
        if (gTitlePortPressed[0] & 0x820) {
            gScoreSaveState = 0;
            SOUND(gScoreConfirmSound);
            return 1;
        }
        if (gTitlePortPressed[0] & 0x50) {
            gScoreSaveState = 0;
            SOUND(gScoreCancelSound);
        }
        setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 220);
        drawTitleString(48, gScoreSlot * 32 + 112, gScorePrefix);
        setTitleFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 220);
        drawTitleNumber(112, gScoreSlot * 32 + 112, gScoreSlot + 1, 1, 0);
        setTitleFont(10, 64, 32, 96, 16, 0, 480, 8192, 0, 220);
        drawTitleString(144, gScoreSlot * 32 + 112, gScorePadHint3);
        break;
    }
    setTitleFont(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    drawTitleString(48, 48, gScoreSaveLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreCount < 8) {
        color = 110;
        if (gScoreSlot == gScoreCount) color = 220;
        setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, color);
        drawTitleString(48, gScoreCount * 32 + 112, gScorePrefix);
        setTitleFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, color);
        drawTitleNumber(112, gScoreCount * 32 + 112, gScoreCount + 1, 1, 0);
        setTitleFont(10, 192, 0, 32, 16, 0, 480, 8192, 0, color);
        drawTitleString(144, gScoreCount * 32 + 112, gScorePadHint3);
    }
    if (gScoreSlot != -1 && gScoreSlot < 8) {
        setTitleFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        setTitleFont(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    drawTitleString(512, 400, gScoreExitLabel);
    if (gScorePadType == 0x23) {
        setTitleFont(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        drawTitleString(64, 400, gScoreTimeHeader);
        drawTitleString(240, 400, gScorePadHint2);
    }
    if (gScorePadType == 0x41) {
        setTitleFont(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        drawTitleString(64, 400, gScorePadHint3);
        drawTitleString(240, 400, gScorePadHint4);
    }
    setTitleFont(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    drawTitleString(144, 400, gScoreExitLabel);
    drawTitleString(320, 400, gScoreActionLabel);
    setTitleFont(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    drawTitleString(96, 400, gScoreSeparator);
    drawTitleString(272, 400, gScoreSeparator);
    return 0;
}
