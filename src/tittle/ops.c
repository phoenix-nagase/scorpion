#include "title_sprite.h"

extern int gMenuScriptError;

int menuSetTextureUV(MenuObject *item, int part, int u, int v) {
    if ((item->mode == 2 || item->mode == 4) && part < item->count) {
        if (u >= 0) {
            ((TitlePart *)item->parts)[part].sprite.u = u;
        }
        if (v >= 0) {
            ((TitlePart *)item->parts)[part].sprite.v = v;
        }
    } else {
        gMenuScriptError = 11;
    }
    ADVANCE();
    return 1;
}

int menuAdoptObject(MenuObject *item, int index) {
    gMenuObjects[index].parent = item;
    ADVANCE();
    return 1;
}

int menuSetParameter(MenuObject *item, int target, int value, int index) {
    switch (target) {
    case 0:
        item->unknown = value;
        break;
    case 1:
        item->parent->unknown = value;
        break;
    case 3:
        gMenuObjects[index].unknown = value;
        break;
    case 4:
        item->parent->unknown = item->unknown;
        break;
    }
    ADVANCE();
    return 1;
}
