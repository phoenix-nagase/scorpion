#include "title_nav.h"

int updateTitleSelectionAlt(MenuObject *obj) {
    int i, selected;
    TitleSprite *sprite;

    __asm__("" : "=r"(selected)); /* FAKE(asm): preserve fallback register for invalid choices */
    for (i = 0; i < 5; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[14].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 64;
    }
    ((TitlePart *)gMenuObjects[14].parts)[3].sprite.r =
        ((TitlePart *)gMenuObjects[14].parts)[3].sprite.g =
        ((TitlePart *)gMenuObjects[14].parts)[3].sprite.b = 128;
    for (i = 5; i < 16; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[14].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 128;
    }
    if (gMenuPadPressed & 0x80008000) {
        obj->unknown = gTitleNavigation[obj->unknown].left;
    }
    if (gMenuPadPressed & 0x20002000) {
        obj->unknown = gTitleNavigation[obj->unknown].right;
    }
    if (gMenuPadPressed & 0xA000A000) {
        func_8004B2A8(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
    } else if ((gMenuPadPressed & 0x50005000) && gTitleNavigation[obj->unknown].choice >= 0) {
        func_8004B2A8(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
        func_8002D680(gTitleChoiceTable[gTitleNavigation[obj->unknown].choice], obj->unknown, gTitleChoiceData, 0);
    }
    if (gMenuPadEvents & 0x08000800) {
        func_8004B2A8(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        ADVANCE();
    } else if ((gMenuPadEvents & 0x00200020) && obj->unknown == 0) {
        func_8004B2A8(gTitleConfirmSound.a, gTitleConfirmSound.b, 127, 127);
        ADVANCE();
    } else if (gMenuPadEvents & 0x01000100) {
        func_8004B2A8(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        func_80024E3C(gTitleOptionPlayer, 0, 0);
    }
    switch (obj->unknown) {
    case 0: selected = 0; break;
    case 1: selected = 2; break;
    case 2: selected = 4; break;
    }
    sprite = &((TitlePart *)gMenuObjects[14].parts)[selected].sprite;
    sprite->r = sprite->g = sprite->b = 128;
    return 2;
}
