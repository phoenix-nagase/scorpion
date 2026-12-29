#include "title_nav.h"

int updateTitleOptionsAlt(MenuObject *obj, int player) {
    int i, selected;
    int old = obj->unknown;
    TitleSprite *sprite;
    TitlePart *parts;
    __asm__("" : "=r"(selected)); /* FAKE(asm): preserve fallback register for invalid choices */
    gTitleOptionPlayer = player;
    gSharedState->unknown[player + 3] = 0;
    for (i = 0; i < 16; i++) {
        TitlePart *p = &((TitlePart *)gMenuObjects[14].parts)[i];
        p->sprite.r = p->sprite.g = p->sprite.b = 64;
    }
    if (obj->unknown < 2) {
        if (!gSharedState->options[gTitleOptionPlayer]) {
            obj->unknown = 0;
        } else {
            obj->unknown = 1;
        }
    }
    if (gMenuPadPressed & 0x10001000) {
        obj->unknown = gTitleOptionLinks[obj->unknown][0];
    }
    if (gMenuPadPressed & 0x40004000) {
        obj->unknown = gTitleOptionLinks[obj->unknown][1];
    }
    if (gMenuPadPressed & 0x80008000) {
        obj->unknown = gTitleOptionLinks[obj->unknown][2];
    }
    if (gMenuPadPressed & 0x20002000) {
        obj->unknown = gTitleOptionLinks[obj->unknown][3];
    }
    if (obj->unknown != old) {
        playPackedCue(gTitleMoveSound.a, gTitleMoveSound.b, 127, 127);
    }
    if (gMenuPadEvents & 0x08000800) {
        playPackedCue(gTitleExitSound.a, gTitleExitSound.b, 127, 127);
        obj->state = 1;
        ADVANCE();
        return 2;
    }
    if (gMenuPadEvents & 0x00200020) {
        if (obj->unknown >= 2) {
            playPackedCue(gTitleSelectSound.a, gTitleSelectSound.b, 127, 127);
        }
        switch (obj->unknown) {
        case 2:
            gMenuObjects[16].flags |= 2;
            break;
        case 3:
            gMenuObjects[17].flags |= 2;
            break;
        case 0:
        case 1:
        default:
            playPackedCue(gTitleConfirmSound.a, gTitleConfirmSound.b, 127, 127);
            obj->state = 1;
            break;
        }
        ADVANCE();
        return 2;
    }
    gSharedState->unknown[gTitleOptionPlayer + 3] = 0;
    switch (obj->unknown) {
    case 0:
        selected = 0;
        break;
    case 1:
        selected = 0;
        break;
    case 2:
        selected = 1;
        gSharedState->options[gTitleOptionPlayer] = 0;
        break;
    case 3:
        selected = 1;
        gSharedState->options[gTitleOptionPlayer] = 1;
        break;
    }
    sprite = &((TitlePart *)gMenuObjects[14].parts)[selected].sprite;
    sprite->r = sprite->g = sprite->b = 128;
    parts = gMenuObjects[14].parts;
    switch (gSharedState->options[player]) {
    case 0: parts[1].sprite.u = 0; break;
    case 1: parts[1].sprite.u = 128; break;
    }
    return 2;
}
