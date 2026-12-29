#include "menu_script.h"

extern void updateTitleBindingSlots(int);
extern volatile unsigned char gScorePadType, gTitlePadType2;

int startTitlePad1(MenuObject *obj) {
    unsigned char pad;
    updateTitleBindingSlots(0);
    pad = gScorePadType;
    switch (pad) {
    case 0x41:
        gMenuObjects[26].flags |= 2;
        break;
    case 0x23:
        gMenuObjects[28].flags |= 2;
        break;
    default:
        obj->state = 1;
        break;
    }
    ADVANCE();
    return 2;
}

int startTitlePad2(MenuObject *obj) {
    unsigned char pad;
    updateTitleBindingSlots(1);
    pad = gTitlePadType2;
    switch (pad) {
    case 0x41:
        gMenuObjects[27].flags |= 2;
        break;
    case 0x23:
        gMenuObjects[29].flags |= 2;
        break;
    default:
        obj->state = 1;
        break;
    }
    ADVANCE();
    return 1;
}
