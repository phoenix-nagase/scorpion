#include "title_nav.h"

extern TitleNav gTitleBindingNav[];
extern int gTitleBindingKeys[];
extern void remapTitleBinding(int, int, int, int);

int updateTitleBindings(MenuObject *obj) {
    int i, selected;
    TitleSprite *sprite;

    for (i = 0; i < 11; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[18].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 64;
    }
    for (; i < 14; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[18].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 128;
    }
    if (gMenuPadPressed & 0x80008000) {
        obj->unknown = gTitleBindingNav[obj->unknown].left;
    }
    if (gMenuPadPressed & 0x20002000) {
        obj->unknown = gTitleBindingNav[obj->unknown].right;
    }
    if (gMenuPadPressed & 0xA000A000) {
        playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
    } else if (gMenuPadPressed & 0x10001000) {
        if (gTitleBindingNav[obj->unknown].choice >= 0) {
            playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
            remapTitleBinding(gTitleBindingKeys[gTitleBindingNav[obj->unknown].choice], obj->unknown, 3, 1);
        }
    } else if (gMenuPadPressed & 0x40004000) {
        if (gTitleBindingNav[obj->unknown].choice >= 0) {
            playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
            remapTitleBinding(gTitleBindingKeys[gTitleBindingNav[obj->unknown].choice], obj->unknown, 3, -1);
        }
    }
    if (gMenuPadEvents & 0x08000800) {
        playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        ADVANCE();
    } else if ((gMenuPadEvents & 0x00200020) && obj->unknown == 0) {
        playPackedCue(gTitleConfirmSound.a, gTitleConfirmSound.b, 127, 127);
        ADVANCE();
    } else if (gMenuPadEvents & 0x00100010) {
        playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        resetControllerBindings(gTitleOptionPlayer, 1, 1);
    }
    if (obj->unknown == 0) selected = 0;
    else selected = obj->unknown + 1;
    sprite = &((TitlePart *)gMenuObjects[18].parts)[selected].sprite;
    sprite->r = sprite->g = sprite->b = 128;
    return 2;
}
