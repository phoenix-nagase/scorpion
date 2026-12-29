#include "types.h"

extern void func_80068844(int);
extern void playSelectionSound(int, int);
#define SOUND(n) do { func_80068844(0); playSelectionSound((n), 0); } while (0)

extern volatile u16 gScorePortPressed[];
extern int gScoreConfirmationChoice, gScoreConfirmation;
extern const char gScoreYesLabel[], gScoreNoLabel[], gScoreCursor[];
extern void func_80028160(int, int, const char *);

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
    func_80028160(256, 300, gScoreYesLabel);
    func_80028160(256, 332, gScoreNoLabel);
    if (gScoreConfirmationChoice) func_80028160(256, 332, gScoreCursor);
    else func_80028160(256, 300, gScoreCursor);
    return 0;
}

extern volatile u8 gScorePadType[];
extern int gScoreSlot, gScoreCount, gScoreSaveState;
extern const char gScoreLoadLabel[], gScoreExitLabel[], gScorePadHint2[], gScorePadHint3[], gScorePadHint4[];
extern const char gScoreActionLabel[], gScoreSeparator[], gScoreSaveLabel[], gScoreTimeHeader[], gScorePrefix[];

extern void func_8003F638(int, int, int, int, int, int, int, int, int, u8);
extern short func_8003F680(int, int, const char *);
extern short func_8003F8B0(int, int, int, int, int);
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
    func_8003F638(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    func_8003F680(-272, -192, gScoreLoadLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreSlot != -1) {
        drawScoreEntry(gScoreCount, gScoreSlot, 220);
        func_8003F638(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        func_8003F638(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    func_8003F680(192, 160, gScoreExitLabel);
    if (gScorePadType[0] == 0x23) {
        func_8003F638(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        func_8003F680(-256, 160, gScoreTimeHeader);
        func_8003F680(-80, 160, gScorePadHint2);
    }
    if (gScorePadType[0] == 0x41) {
        func_8003F638(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        func_8003F680(-256, 160, gScorePadHint3);
        func_8003F680(-80, 160, gScorePadHint4);
    }
    func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    func_8003F680(-176, 160, gScoreLoadLabel + 8); /* ALIAS: exit label follows the load label */
    func_8003F680(0, 160, gScoreActionLabel);
    func_8003F638(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    func_8003F680(-224, 160, gScoreSeparator);
    func_8003F680(-48, 160, gScoreSeparator);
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
        func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, 220);
        func_8003F680(-272, gScoreSlot * 32 - 128, gScorePrefix);
        func_8003F638(10, 128, 16, 8, 16, 0, 480, 8192, 0, 220);
        func_8003F8B0(-208, gScoreSlot * 32 - 128, gScoreSlot + 1, 1, 0);
        func_8003F638(10, 64, 32, 96, 16, 0, 480, 8192, 0, 220);
        func_8003F680(-176, gScoreSlot * 32 - 128, gScorePadHint3);
        break;
    }
    func_8003F638(10, 16, 16, 40, 16, 0, 480, 8192, 0, 220);
    func_8003F680(-272, -192, gScoreSaveLabel);
    drawScoreTable(gScoreCount, gScoreSlot);
    if (gScoreCount < 8) {
        color = 110;
        if (gScoreSlot == gScoreCount) color = 220;
        func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, color);
        func_8003F680(-272, gScoreCount * 32 - 128, gScorePrefix);
        func_8003F638(10, 128, 16, 8, 16, 0, 480, 8192, 0, color);
        func_8003F8B0(-208, gScoreCount * 32 - 128, gScoreCount + 1, 1, 0);
        func_8003F638(10, 192, 0, 32, 16, 0, 480, 8192, 0, color);
        func_8003F680(-176, gScoreCount * 32 - 128, gScorePadHint3);
    }
    if (gScoreSlot != -1 && gScoreSlot < 8) {
        func_8003F638(10, 0, 224, 64, 32, 0, 480, 4096, 0, 110);
    } else {
        func_8003F638(10, 0, 224, 64, 32, 0, 480, 4096, 0, 220);
    }
    func_8003F680(192, 160, gScoreExitLabel);
    if (gScorePadType[0] == 0x23) {
        func_8003F638(10, 0, 64, 16, 16, 0, 480, 8192, 0, 127);
        func_8003F680(-256, 160, gScoreTimeHeader);
        func_8003F680(-80, 160, gScorePadHint2);
    }
    if (gScorePadType[0] == 0x41) {
        func_8003F638(10, 0, 0, 16, 16, 0, 480, 8192, 0, 127);
        func_8003F680(-256, 160, gScorePadHint3);
        func_8003F680(-80, 160, gScorePadHint4);
    }
    func_8003F638(10, 0, 0, 32, 16, 0, 480, 8192, 0, 127);
    func_8003F680(-176, 160, gScoreLoadLabel + 8); /* ALIAS: exit label follows the load label */
    func_8003F680(0, 160, gScoreActionLabel);
    func_8003F638(10, 128, 16, 8, 16, 0, 480, 8192, 0, 127);
    func_8003F680(-224, 160, gScoreSeparator);
    func_8003F680(-48, 160, gScoreSeparator);
    return 0;
}
