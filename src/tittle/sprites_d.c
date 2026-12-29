#include "title_sprite.h"

extern const int *gTitleScriptTable[];
extern TitlePart gTitleParts8[];

void initTitleSprites8(MenuObject *obj, MenuObject *parent) {
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[63]);
    obj->count = 1;
    obj->parts = gTitleParts8;
    for (i = 0; i < 1; i++) {
        TitleSprite *p;
        gTitleParts8[i].x = gTitleParts8[i].y = 0;
        p = &gTitleParts8[i].sprite;
        p->attr = 0;
        p->w = 96;
        p->h = 24;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 48;
        p->cy = 483;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        gTitleParts8[i].sprite.tpage = GetTPage(0, 0, 896, 256);
    }
    gTitleParts8[0].sprite.w = 64;
    gTitleParts8[0].sprite.h = 32;
    gTitleParts8[0].sprite.u = 0;
    gTitleParts8[0].sprite.v = 0;
    gTitleParts8[0].sprite.cx = 0;
    gTitleParts8[0].sprite.tpage = GetTPage(0, 0, 896, 256);
}
