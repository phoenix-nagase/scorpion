#include "title_nav.h"

extern int gMenuCdMono, gMenuCdState, gMenuCdSync;
extern int gTitleOptionTimer, gTitleTimer, gTitleCdActive;
extern int gTitleTrackNumber, gTitleTrackActive, gTitleTrackChoice, gTitleTrackWidth, gTitleTrackDelay;
extern int gTitleTrackLinks[][4];
extern TitlePart gTitleParts0[];
extern void loadTitleNames(int), drawTitleDigits(int), stopMenuTrack(void);
extern void enableSoundMono(void), enableSoundStereo(void);

int titleSoundTest(MenuObject *obj) {
    int i, changed;
    register int selected __asm__("$18"); /* FAKE(asm): preserve selection across calls */
    __asm__("" : "=r"(selected)); /* FAKE(asm): preserve fallback for invalid menu choice */
    changed = 0;
    if (gSharedState->options[2] == 1) gTitleParts0[6].sprite.attr = 0;
    else gTitleParts0[6].sprite.attr = 0x80000000;
    for (i = 0; i < 6; ++i) gTitleParts0[i].sprite.attr = 0x80000000;
    switch (gTitleOptionTimer) {
    case 0:
        gTitleCdActive = 0;
        gMenuCdState = 5;
        if (gSharedState->options[2]) obj->unknown = 5;
        else obj->unknown = 4;
        gTitleTrackChoice = obj->unknown;
        gTitleTrackNumber = 1;
        gTitleTrackActive = 0;
        gTitleTrackWidth = 0;
        loadTitleNames(11);
        gTitleTrackDelay = 108000;
        gTitleOptionTimer++;
        break;
    case 1:
        if (gMenuPadPressed & 0x10001000) obj->unknown = gTitleTrackLinks[obj->unknown][0];
        else if (gMenuPadPressed & 0x40004000) obj->unknown = gTitleTrackLinks[obj->unknown][1];
        else if (gMenuPadPressed & 0x80008000) obj->unknown = gTitleTrackLinks[obj->unknown][2];
        else if (gMenuPadPressed & 0x20002000) obj->unknown = gTitleTrackLinks[obj->unknown][3];
        if (obj->unknown < 2) {
            if (!gTitleTrackActive && (gMenuPadEvents & 0x50005000)) {
                gTitleTrackActive = 1;
                changed = 1;
            }
            if (gMenuPadEvents & 0x80008000) {
                gTitleParts0[0].sprite.attr = 0;
                if (--gTitleTrackNumber <= 0) gTitleTrackNumber = 11;
                changed = 1;
            } else if (gMenuPadEvents & 0x20002000) {
                gTitleParts0[2].sprite.attr = 0;
                if (++gTitleTrackNumber >= 12) gTitleTrackNumber = 1;
                changed = 1;
            }
        }
        if ((obj->unknown == 2 || obj->unknown == 3) && (gMenuPadEvents & 0xA000A000)) {
            if (gSharedState->options[2] == 1) {
                enableSoundStereo();
                gMenuCdMono = 0;
            } else {
                enableSoundMono();
                gMenuCdMono = 1;
            }
            gTitleTrackActive = 0;
            gMenuCdState = 5;
        }
        if (gMenuPadEvents & 0x08000800) {
            playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
            gMenuCdState = 5;
            changed = 0;
            gTitleOptionTimer++;
        }
        if ((gMenuPadEvents & 0x00200020) && obj->unknown >= 4) {
            playPackedCue(gTitleConfirmSound.a, gTitleConfirmSound.b, 127, 127);
            gMenuCdState = 5;
            changed = 0;
            gTitleOptionTimer++;
        }
        break;
    case 2:
        gTitleCdActive = 0;
        stopMenuTrack();
        ADVANCE();
        gTitleOptionTimer = 0;
        return 2;
    }
    if (changed) {
        gTitleCdActive = 0;
        loadTitleNames(gTitleTrackNumber - 1);
        gTitleTrackDelay = 0;
        gTitleTrackWidth = 0;
    }
    if (++gTitleTrackDelay == 60) {
        gTitleCdActive = 1;
        gMenuCdState = 2;
        gMenuCdSync = gTitleTrackNumber - 1;
    }
    gTitleParts0[7].x = 51 + (16 - gTitleTrackWidth) * 16;
    gTitleParts0[7].sprite.w = gTitleTrackWidth * 16;
    if (gTitleTrackWidth < 16 && !(gTitleTimer % 15)) gTitleTrackWidth++;
    switch (obj->unknown) {
    case 0: case 1: selected = 1; break;
    case 2: selected = 3; gSharedState->options[2] = 0; break;
    case 3: selected = 4; gSharedState->options[2] = 1; break;
    case 4: case 5: selected = 5; break;
    }
    gTitleParts0[selected].sprite.attr = 0;
    if (obj->unknown != gTitleTrackChoice) {
        playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
    }
    gTitleTrackChoice = obj->unknown;
    drawTitleDigits(gTitleTrackNumber);
    return 2;
}
