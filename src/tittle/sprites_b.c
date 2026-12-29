#include "title_sprite.h"

extern TitlePart gTitleParts3[];

void initTitleSprites3(MenuObject *obj, MenuObject *parent, const int *code) {
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 3;
    obj->parts = gTitleParts3;
    for (i = 0; i < 3; i++) {
        TitleSprite *p;
        gTitleParts3[i].x = gTitleParts3[i].y = 0;
        p = &gTitleParts3[i].sprite;
        p->attr = 0;
        p->w = 192;
        p->h = 112;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 16;
        p->cy = 483;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        gTitleParts3[i].sprite.tpage = GetTPage(0, 0, 832, 256);
    }
    gTitleParts3[0].sprite.w = 32;
    gTitleParts3[0].sprite.h = 32;
    gTitleParts3[0].sprite.v = 64;
    gTitleParts3[0].sprite.cx = 32;
    gTitleParts3[0].sprite.tpage = GetTPage(0, 0, 960, 0);
    gTitleParts3[2].sprite.h = 64;
    gTitleParts3[2].sprite.v = 112;
    gTitleParts3[0].x = 68;
    gTitleParts3[0].y = 310;
    gTitleParts3[1].x = 312;
    gTitleParts3[1].y = 128;
    gTitleParts3[2].x = 312;
    gTitleParts3[2].y = 328;
}

extern TitlePart gTitleParts4[];

void initTitleSprites4(MenuObject *obj, MenuObject *parent, const int *code) {
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 16;
    obj->parts = gTitleParts4;
    for (i = 0; i < 16; i++) {
        TitleSprite *p;
        gTitleParts4[i].x = gTitleParts4[i].y = 0;
        p = &gTitleParts4[i].sprite;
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
        gTitleParts4[i].sprite.tpage = GetTPage(0, 0, 896, 256);
    }
    gTitleParts4[0].sprite.w = 64;
    gTitleParts4[0].sprite.h = 32;
    gTitleParts4[0].sprite.u = 192;
    gTitleParts4[0].sprite.v = 224;
    gTitleParts4[0].sprite.cx = 32;
    gTitleParts4[0].sprite.tpage = GetTPage(0, 0, 960, 0);
    gTitleParts4[1].sprite.w = 128;
    gTitleParts4[1].sprite.h = 32;
    gTitleParts4[1].sprite.v = 192;
    gTitleParts4[1].sprite.cx = 32;
    gTitleParts4[1].sprite.tpage = GetTPage(0, 0, 960, 0);
    gTitleParts4[15].sprite.w = 64;
    gTitleParts4[15].sprite.h = 24;
    gTitleParts4[15].sprite.u = 192;
    gTitleParts4[15].sprite.v = 48;
    gTitleParts4[0].x = 64;
    gTitleParts4[0].y = 400;
    gTitleParts4[1].x = 64;
    gTitleParts4[1].y = 350;
    gTitleParts4[2].x = 210;
    gTitleParts4[2].y = 206;
    gTitleParts4[3].x = 210;
    gTitleParts4[3].y = 161;
    gTitleParts4[4].x = 210;
    gTitleParts4[4].y = 116;
    gTitleParts4[5].x = 300;
    gTitleParts4[5].y = 76;
    gTitleParts4[6].x = 427;
    gTitleParts4[6].y = 76;
    gTitleParts4[7].x = 514;
    gTitleParts4[7].y = 112;
    gTitleParts4[8].x = 514;
    gTitleParts4[8].y = 157;
    gTitleParts4[9].x = 514;
    gTitleParts4[9].y = 217;
    gTitleParts4[10].x = 358;
    gTitleParts4[10].y = 256;
    gTitleParts4[11].x = 460;
    gTitleParts4[11].y = 404;
    gTitleParts4[12].x = 262;
    gTitleParts4[12].y = 404;
    gTitleParts4[13].x = 460;
    gTitleParts4[13].y = 300;
    gTitleParts4[14].x = 262;
    gTitleParts4[14].y = 300;
    gTitleParts4[15].x = 420;
    gTitleParts4[15].y = 228;
}
