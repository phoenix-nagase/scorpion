#include "stop_menu.h"
#include "lines.h"

void initStopRows(MenuObject *obj) {
    int i, j;
    obj->flags = 3;
    obj->mode = 2;
    obj->offsetX = obj->offsetY = 0;
    obj->value = 0x8000;
    obj->parent = gStopTextScript;
    obj->state = 0;
    obj->unknown = 0;
    obj->first = (MenuChain *)-1;
    obj->script = (MenuChain *)-1;
    obj->count = 1;
    obj->parts = &gStopList;
    gStopList.width = 21;
    gStopList.height = 15;
    gStopList.lines = gStopLines;
    gStopList.count = 17;
    gStopList.rows = gStopRows;
    for (i = 0; i < 17; i++) {
        gStopRows[i].state = 0;
        j = i + 1;
        if (j >= 17) j = 0;
        gStopRows[i].next = &gStopRows[j];
        j = i - 1;
        if (j < 0) j = 16;
        gStopRows[i].prev = &gStopRows[j];
        initMenuSprite(&gStopRows[i].sprite);
        gStopRows[i].sprite.w = 256;
        gStopRows[i].sprite.h = 15;
        gStopRows[i].sprite.x = 32;
        gStopRows[i].sprite.y = (i - 1) * 18;
    }
    for (i = 0; i < 16; i++) {
        gStopRows[i].sprite.v = i * 16;
        gStopRows[i].rect.x = 320;
        gStopRows[i].rect.y = i * 16;
        gStopRows[i].rect.w = 4;
        gStopRows[i].rect.h = 15;
    }
    for (; i < 17; i++) {
        gStopRows[i].sprite.tpage = GetTPage(0, 0, 320, 256);
        gStopRows[i].sprite.v = (i % 16) * 16;
        gStopRows[i].rect.x = 320;
        gStopRows[i].rect.y = (i % 16) * 16 + 256;
        gStopRows[i].rect.w = 4;
        gStopRows[i].rect.h = 16;
    }
    gStopClutFields[2] = 0;
    gStopClutY = 480;
    gStopClutWidth = 2;
    gStopClutHeight = 1;
    LoadImage(&gStopClut, gStopPalette);
}
