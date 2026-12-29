#include "title_nav.h"

typedef struct { int u, v; } BindingUV;
extern BindingUV gTitleBindingIcons[], gTitleBindingIconsAlt[];

int drawTitleBindingsAlt(MenuObject *obj) {
    TitlePart *p = gMenuObjects[14].parts;
    int layout, i, j; /* The options table only supplies layouts 0 and 1. */
    switch (gSharedState->options[obj->unknown]) {
    case 0:
        p[13].sprite.attr = 0x80000000;
        p[14].sprite.attr = 0x80000000;
        layout = 0;
        break;
    case 1:
        p[13].sprite.attr = 0;
        p[14].sprite.attr = 0;
        layout = 1;
        break;
    }
    p += 2;
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 13; j++) {
            if (gTitleChoiceTable[i] & gSharedState->bindings[gTitleOptionPlayer][layout][j]) {
                if (layout == 0) {
                    p[i].sprite.u = gTitleBindingIcons[j].u;
                    p[i].sprite.v = gTitleBindingIcons[j].v;
                } else {
                    p[i].sprite.u = gTitleBindingIconsAlt[j].u;
                    p[i].sprite.v = gTitleBindingIconsAlt[j].v;
                }
            }
        }
    }
    return 2;
}
