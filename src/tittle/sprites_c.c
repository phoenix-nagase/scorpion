#include "title_sprite.h"

extern TitlePart gTitleParts5[];

void initTitleSprites5(MenuObject *obj, MenuObject *parent, const int *code) {
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 1;
    obj->parts = gTitleParts5;
    gTitleParts5[0].x = gTitleParts5[0].y = 0;
    gTitleParts5[0].sprite.attr = 0;
    gTitleParts5[0].sprite.w = 192;
    gTitleParts5[0].sprite.h = 24;
    gTitleParts5[0].sprite.tpage = 0;
    gTitleParts5[0].sprite.u = gTitleParts5[0].sprite.v = 0;
    gTitleParts5[0].sprite.x = gTitleParts5[0].sprite.y = 0;
    gTitleParts5[0].sprite.cx = 32;
    gTitleParts5[0].sprite.cy = 483;
    gTitleParts5[0].sprite.r = gTitleParts5[0].sprite.g = gTitleParts5[0].sprite.b = 128;
    gTitleParts5[0].sprite.mx = gTitleParts5[0].sprite.my = 0;
    gTitleParts5[0].sprite.scaleX = gTitleParts5[0].sprite.scaleY = 4096;
    gTitleParts5[0].sprite.rotation = 0;
    gTitleParts5[0].sprite.v = 224;
    gTitleParts5[0].sprite.tpage = GetTPage(0, 0, 960, 0);
}

extern const int *gTitleScriptTable[];
extern TitlePart gTitleParts6[];

void initTitleSprites6(MenuObject *obj, MenuObject *parent) {
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[17]);
    obj->count = 5;
    obj->parts = gTitleParts6;
    for (i = 0; i < 5; i++) {
        TitleSprite *p;
        gTitleParts6[i].x = gTitleParts6[i].y = 0;
        p = &gTitleParts6[i].sprite;
        p->attr = 0;
        p->w = 112;
        p->h = 88;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 64;
        p->cy = 483;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        gTitleParts6[i].sprite.tpage = GetTPage(0, 0, 960, 256);
    }
    gTitleParts6[1].sprite.u = 112;
    gTitleParts6[2].sprite.v = 88;
    gTitleParts6[2].sprite.h = 40;
    gTitleParts6[3].sprite.u = 112;
    gTitleParts6[3].sprite.v = 88;
    gTitleParts6[3].sprite.h = 40;
    gTitleParts6[4].sprite.v = 128;
    gTitleParts6[4].sprite.w = 40;
    gTitleParts6[4].sprite.h = 16;
}

extern TitlePart gTitleParts7[];

void initTitleSprites7(MenuObject *obj, MenuObject *parent) {
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[16]);
    obj->count = 2;
    obj->parts = gTitleParts7;
    for (i = 0; i < 2; i++) {
        TitleSprite *p;
        gTitleParts7[i].x = gTitleParts7[i].y = 0;
        p = &gTitleParts7[i].sprite;
        p->attr = 0;
        p->w = 256;
        p->h = 240;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 0;
        p->cy = 482;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        gTitleParts7[i].sprite.tpage = GetTPage(0, 0, 640, 256);
    }
    gTitleParts7[1].sprite.w = 64;
    gTitleParts7[1].sprite.tpage = GetTPage(0, 0, 704, 256);
}
