#include "title_nav.h"

typedef struct { int u, v; } BindingUV;
extern BindingUV gTitleBindingIcons[], gTitleBindingIconsAlt[];
extern int gTitleBindingKeys[];

int drawTitleBindings(MenuObject *obj) {
    TitlePart *p = gMenuObjects[18].parts;
    int layout, i, j; /* The options table only supplies layouts 0 and 1. */
    switch (gSharedState->options[obj->unknown]) {
    case 0:
        p[3].sprite.attr = 0x80000000;
        p[6].sprite.attr = 0x80000000;
        layout = 2;
        break;
    case 1:
        p[3].sprite.attr = 0;
        p[6].sprite.attr = 0;
        layout = 3;
        break;
    }
    p += 2;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 13; j++) {
            if (gTitleBindingKeys[i] & gSharedState->bindings[gTitleOptionPlayer][layout][j]) {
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
    if (layout == 2) {
        p[8].sprite.u = p[8].sprite.v = 0;
    } else {
        switch (gSharedState->bindings[gTitleOptionPlayer][layout][13]) {
        case 0: p[8].sprite.u = 96; p[8].sprite.v = 0; break;
        case 1: p[8].sprite.u = 96; p[8].sprite.v = 168; break;
        case 2: p[8].sprite.u = 96; p[8].sprite.v = 216; break;
        }
    }
    return 2;
}
