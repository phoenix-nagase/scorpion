#include "title_nav.h"

extern TitleNav gTitleBindingNavAlt[];
extern void remapTitleBindingAlt(int, int, int, int);

int updateTitleBindingsAlt(MenuObject *obj) {
    int i, selected;
    TitleSprite *sprite;

    for (i = 0; i < 15; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[14].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 64;
    }
    ((TitlePart *)gMenuObjects[14].parts)[15].sprite.r =
        ((TitlePart *)gMenuObjects[14].parts)[15].sprite.g =
        ((TitlePart *)gMenuObjects[14].parts)[15].sprite.b = 128;
    if (gMenuPadPressed & 0x80008000) {
        obj->unknown = gTitleBindingNavAlt[obj->unknown].left;
    }
    if (gMenuPadPressed & 0x20002000) {
        obj->unknown = gTitleBindingNavAlt[obj->unknown].right;
    }
    if (gMenuPadPressed & 0xA000A000) {
        playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
    } else if (gMenuPadPressed & 0x10001000) {
        if (gTitleBindingNavAlt[obj->unknown].choice >= 0) {
            playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
            remapTitleBindingAlt(gTitleChoiceTable[gTitleBindingNavAlt[obj->unknown].choice], obj->unknown, 1, 1);
        }
    } else if (gMenuPadPressed & 0x40004000) {
        if (gTitleBindingNavAlt[obj->unknown].choice >= 0) {
            playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
            remapTitleBindingAlt(gTitleChoiceTable[gTitleBindingNavAlt[obj->unknown].choice], obj->unknown, 1, -1);
        }
    }
    if (gMenuPadEvents & 0x08000800) {
        playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        ADVANCE();
    } else if ((gMenuPadEvents & 0x00200020) && obj->unknown == 0) {
        playPackedCue(gTitleConfirmSound.a, gTitleConfirmSound.b, 127, 127);
        ADVANCE();
    } else if (gMenuPadEvents & 0x01000100) {
        playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        resetControllerBindings(gTitleOptionPlayer, 0, 1);
    }
    if (obj->unknown == 0) selected = 0;
    else selected = obj->unknown + 1;
    sprite = &((TitlePart *)gMenuObjects[14].parts)[selected].sprite;
    sprite->r = sprite->g = sprite->b = 128;
    return 2;
}
