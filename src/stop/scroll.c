#include "stop_menu.h"

extern void blitStopRow(StopList *, StopRow *, int);
extern const MenuOpcode gStopOpcodes[];
extern MenuObject *gStopImageScript;
extern MenuObject gStopTextCode[], gStopImageCode[];
extern TitlePart gStopImage;

void scrollStopRows(MenuObject *obj, int limit, int step) {
    StopList *list;
    StopRow *row;
    int index, slot;
    StopRow *prev;
    register int base __asm__("$2"); /* FAKE(asm): retain previous row number in v0 */
    obj->offsetY += step;
    if ((obj->offsetY / 256) % 18 == 0) {
        list = obj->parts;
        slot = obj->offsetY / -4608 % 17;
        if (slot < 0) slot += list->count;
        row = &list->rows[slot];
        index = row->next->index - 1;
        if (row->index != index) blitStopRow(list, row, index);
        prev = row->prev;
        base = row->next->index - 2;
        index = base + list->count;
        if (prev->index != index) blitStopRow(list, prev, index);
    }
    if (step >= 0) {
        if (obj->offsetY >= limit << 8) obj->state += 3;
    } else {
        if (obj->offsetY <= limit << 8) obj->state += 3;
    }
}

void setStopPosition(MenuObject *obj, int x, int y) {
    obj->offsetX = x << 8;
    obj->offsetY = y << 8;
    obj->state += 3;
}

void populateStopRows(MenuObject *obj) {
    StopList *list = obj->parts;
    int slot = obj->offsetY / -4608 % 17;
    StopRow *row;
    int index, i;
    if (slot < 0) slot += list->count;
    row = &list->rows[slot];
    index = obj->offsetY / 4608 - 1;
    for (i = 0; i < list->count; i++) {
        blitStopRow(list, row, index);
        row = row->next;
        index++;
    }
    obj->state++;
}

void stopScriptNop(void) {
}

void runStopScript(MenuObject *obj) {
    int args[4];
    int i;
    for (i = 0; i < gStopOpcodes[((int *)obj->parent)[obj->state]].argCount; i++) {
        args[i] = ((int *)obj->parent)[i + obj->state + 1];
    }
    gStopOpcodes[((int *)obj->parent)[obj->state]].handler(obj, args[0], args[1], args[2]);
}

void initStopScripts(void) {
    gStopImageScript = gStopImageCode;
    gStopTextScript = gStopTextCode;
}

void initStopImage(MenuObject *obj) {
    obj->flags = 3;
    obj->mode = 1;
    obj->offsetX = obj->offsetY = 0;
    obj->x = obj->y = 4096;
    obj->value = 0x8000;
    obj->parent = gStopImageScript;
    obj->state = 0;
    obj->unknown = 0;
    obj->first = (MenuChain *)-1;
    obj->script = (MenuChain *)-1;
    obj->count = 1;
    obj->parts = &gStopImage;
    gStopImage.x = gStopImage.y = 0;
    gStopImage.sprite.attr = 0x1000000;
    gStopImage.sprite.w = 240;
    gStopImage.sprite.h = 184;
    gStopImage.sprite.tpage = 0;
    gStopImage.sprite.u = gStopImage.sprite.v = 0;
    gStopImage.sprite.x = gStopImage.sprite.y = 0;
    gStopImage.sprite.cx = 0;
    gStopImage.sprite.cy = 481;
    gStopImage.sprite.r = gStopImage.sprite.g = gStopImage.sprite.b = 128;
    gStopImage.sprite.mx = gStopImage.sprite.my = 0;
    gStopImage.sprite.scaleX = gStopImage.sprite.scaleY = 4096;
    gStopImage.sprite.rotation = 0;
    gStopImage.sprite.tpage = GetTPage(0, 0, 384, 256);
    gStopImage.sprite.mx = 120;
    gStopImage.sprite.my = 92;
}
