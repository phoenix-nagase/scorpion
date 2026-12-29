#include "title_nav.h"

extern int gTitleModeLinks[][4];
#define SOUND(e) playPackedCue(e.a, e.b, 127, 127)

int selectTitleMode(MenuObject *obj) {
    int previous = obj->unknown;
    int i, j;
    TitleSprite *sprite;
    for (i = 0; i < 5; i++) {
        int offset = i * sizeof(TitlePart);
        TitlePart *part = (TitlePart *)((char *)obj->parts + offset);
        part->sprite.r = part->sprite.g = part->sprite.b = 64;
    }
    if (gMenuPadPressed & 0x10001000) obj->unknown = gTitleModeLinks[obj->unknown][0];
    if (gMenuPadPressed & 0x40004000) obj->unknown = gTitleModeLinks[obj->unknown][1];
    if (gMenuPadPressed & 0x80008000) obj->unknown = gTitleModeLinks[obj->unknown][2];
    if (gMenuPadPressed & 0x20002000) obj->unknown = gTitleModeLinks[obj->unknown][3];
    if (obj->unknown != previous) SOUND(gTitleMoveSound);
    if (gMenuPadEvents & 0x08000800) {
        SOUND(gTitleExitSound);
        obj->parent->state = 1;
    } else if (gMenuPadEvents & 0x00200020) {
        if (obj->unknown < 4) SOUND(gTitleSelectSound);
        switch (obj->unknown) {
        case 0:
            gMenuObjects[13].flags |= 2;
            break;
        case 1:
            gMenuObjects[41].flags |= 2;
            break;
        case 2:
            gMenuObjects[42].flags |= 2;
            break;
        case 3:
            gMenuObjects[43].flags |= 2;
            break;
        case 4:
        case 5:
        default:
            SOUND(gTitleExitSound);
            obj->parent->state = 1;
            break;
        }
        ADVANCE();
    }
    j = obj->unknown;
    if (j == 5) j = 4;
    sprite = &((TitlePart *)obj->parts)[j].sprite;
    sprite->r = sprite->g = sprite->b = 128;
    return 2;
}

extern short gTitleSequence;
extern int gTitleRenderState;
extern void setSequencePlayback(short, int, int);

int applyTitleMode(MenuObject *obj) {
    int *state, *state2;
    switch (obj->state) {
    case 0:
        state = (int *)gSharedState;
        state[0] = 0;
        state[0x1C0 / 4] = 5;
        gTitleRenderState = 1;
        return 2;
    case 1:
        SOUND(gTitleSelectSound);
        state2 = (int *)gSharedState;
        state2[0] = 0;
        state2[0x1C0 / 4] = 3;
        gTitleRenderState = 1;
        return 2;
    case 2:
        SOUND(gTitleSelectSound);
        gMenuObjects[11].flags |= 2;
        break;
    case 3:
        gMenuObjects[1].flags |= 2;
        setSequencePlayback(gTitleSequence, 1, 1);
        break;
    }
    ADVANCE();
    return 1;
}
