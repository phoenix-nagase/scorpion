#include "title_sprite.h"

extern const int *gTitleScriptTable[];

extern TitlePart gTitleParts9[];

void initTitleSprites9(MenuObject *obj, MenuObject *parent) {
    MenuChain *chain;
    MenuScript *script;
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[5]);
    obj->count = 3;
    obj->parts = gTitleParts9;
    chain = obj->first;
    script = chain->head;
    script->next = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    script->next->next = 0;
    script->next->code = gTitleScriptTable[6];
    script->next->pc = 0;
    script->next->counter = 0;
    script->next->loopStart = -1;
    script->next->loopCount = -1;
    script = script->next;
    script->next = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    script->next->next = 0;
    script->next->code = gTitleScriptTable[7];
    script->next->pc = 0;
    script->next->counter = 0;
    script->next->loopStart = -1;
    script->next->loopCount = -1;
    script = script->next;
    script->next = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    script->next->next = 0;
    script->next->code = gTitleScriptTable[8];
    script->next->pc = 0;
    script->next->counter = 0;
    script->next->loopStart = -1;
    script->next->loopCount = -1;
    chain->next = &gTitleChains[gTitleChainCount];
    gTitleChainCount++;
    chain->next->next = 0;
    chain->next->head = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    chain->next->head->next = 0;
    chain->next->head->code = gTitleScriptTable[9];
    chain->next->head->pc = 0;
    chain->next->head->counter = 0;
    chain->next->head->loopStart = -1;
    chain->next->head->loopCount = -1;
    for (i = 0; i < 3; i++) {
        TitleSprite *p;
        gTitleParts9[i].x = gTitleParts9[i].y = 0;
        p = &gTitleParts9[i].sprite;
        p->attr = 0x1000000;
        p->w = 256;
        p->h = 256;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 0;
        p->cy = 481;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
        gTitleParts9[i].sprite.tpage = GetTPage(0, 0, 640, 256);
    }
}

extern TitlePart gTitleParts10[];

void initTitleSprites10(MenuObject *obj, MenuObject *parent) {
    MenuChain *chain;
    MenuScript *script;
    int i;
    obj->flags = 1;
    obj->mode = 2;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[2]);
    obj->count = 6;
    obj->parts = gTitleParts10;
    chain = obj->first;
    script = chain->head;
    script->next = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    script->next->next = 0;
    script->next->code = gTitleScriptTable[3];
    script->next->pc = 0;
    script->next->counter = 0;
    script->next->loopStart = -1;
    script->next->loopCount = -1;
    chain->next = &gTitleChains[gTitleChainCount];
    gTitleChainCount++;
    chain->next->next = 0;
    chain->next->head = &gTitleScripts[gTitleScriptCount];
    gTitleScriptCount++;
    chain->next->head->next = 0;
    chain->next->head->code = gTitleScriptTable[4];
    chain->next->head->pc = 0;
    chain->next->head->counter = 0;
    chain->next->head->loopStart = -1;
    chain->next->head->loopCount = -1;
    for (i = 0; i < 6; i++) {
        TitleSprite *p;
        gTitleParts10[i].x = gTitleParts10[i].y = 0;
        p = &gTitleParts10[i].sprite;
        p->attr = 0x1000000;
        p->w = 0;
        p->h = 128;
        p->tpage = 0;
        p->u = p->v = 0;
        p->x = p->y = 0;
        p->cx = 0;
        p->cy = 480;
        p->r = p->g = p->b = 128;
        p->mx = p->my = 0;
        p->scaleX = p->scaleY = 4096;
        p->rotation = 0;
    }
    gTitleParts10[0].sprite.w = 192;
    gTitleParts10[1].sprite.w = 256;
    gTitleParts10[2].sprite.w = 80;
    gTitleParts10[3].sprite.w = 64;
    gTitleParts10[3].sprite.h = 119;
    gTitleParts10[4].sprite.w = 256;
    gTitleParts10[4].sprite.h = 119;
    gTitleParts10[5].sprite.w = 240;
    gTitleParts10[5].sprite.h = 88;
    gTitleParts10[0].sprite.tpage = GetTPage(0, 0, 640, 0);
    gTitleParts10[1].sprite.tpage = GetTPage(0, 0, 640, 0);
    gTitleParts10[1].sprite.v = 128;
    gTitleParts10[2].sprite.tpage = GetTPage(0, 0, 768, 0);
    gTitleParts10[2].sprite.v = 128;
    gTitleParts10[3].sprite.tpage = GetTPage(0, 0, 704, 0);
    gTitleParts10[3].sprite.u = 64;
    gTitleParts10[4].sprite.tpage = GetTPage(0, 0, 768, 0);
    gTitleParts10[5].sprite.tpage = GetTPage(0, 0, 832, 0);
    gTitleParts10[5].sprite.v = 168;
}
