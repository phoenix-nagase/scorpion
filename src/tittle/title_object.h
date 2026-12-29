#ifndef TITLE_OBJECT_H
#define TITLE_OBJECT_H

#include "menu_script.h"

extern int gTitleChainCount;
extern int gTitleScriptCount;
extern MenuChain gTitleChains[];
extern MenuScript gTitleScripts[];

typedef struct {
    int attr;
    short x0, y0, x1, y1;
    unsigned char r, g, b, pad;
} TitleLine;

#define INIT_TITLE_SCRIPT(obj, parentObj, scriptCode) \
    { \
        obj->offsetX = obj->offsetY = 0; \
        obj->value = 0x8000; \
        obj->x = obj->y = 0x100000; \
        obj->parent = (parentObj); \
        obj->state = -1; \
        obj->unknown = 0; \
        obj->first = &gTitleChains[gTitleChainCount]; \
        obj->script = &gTitleChains[gTitleChainCount]; \
        gTitleChains[gTitleChainCount].next = 0; \
        gTitleChains[gTitleChainCount].head = &gTitleScripts[gTitleScriptCount]; \
        gTitleScripts[gTitleScriptCount].next = 0; \
        gTitleScripts[gTitleScriptCount].code = (scriptCode); \
        gTitleScripts[gTitleScriptCount].pc = 0; \
        gTitleScripts[gTitleScriptCount].counter = 0; \
        gTitleScripts[gTitleScriptCount].loopStart = -1; \
        gTitleScripts[gTitleScriptCount].loopCount = -1; \
        gTitleChainCount++; \
        gTitleScriptCount++; \
    }

#endif
