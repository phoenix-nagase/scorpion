#include "stop_menu.h"

extern struct { int mode, fields[111], next; } *gSharedState;
extern int gStopDone, gStopTextureCounter;
extern int *gMenuResources[];
extern int uploadMenuTim(int *);

void endStopSequence(void) {
    gSharedState->mode = 0;
    gSharedState->next = 5;
    gStopDone = 1;
}

void setStopPage(MenuObject *obj, int x, int y) {
    ((TitlePart *)obj->parts)->sprite.tpage = GetTPage(0, 0, x, y / 256 * 256);
    obj->state += 3;
}

void scaleStopPart(MenuObject *obj, int x, int y) {
    obj->x = x << 8;
    obj->y = y << 8;
    ((TitlePart *)obj->parts)->sprite.rotation = 0;
    obj->state += 3;
}

void hideStopPart(MenuObject *obj) {
    obj->flags |= 4;
    obj->state++;
}

void showStopPart(MenuObject *obj) {
    obj->flags &= ~4;
    obj->state++;
}

void waitStopYUp(MenuObject *obj, int i, int limit) {
    if (gStopObjects[i].offsetY >= limit << 8) obj->state += 3;
}

void waitStopYDown(MenuObject *obj, int i, int limit) {
    if (gStopObjects[i].offsetY <= limit << 8) obj->state += 3;
}

void waitStopRise(MenuObject *obj, int i, int limit) {
    if (gStopObjects[i].value >= limit << 8) obj->state += 3;
}

void waitStopFall(MenuObject *obj, int i, int limit) {
    if (gStopObjects[i].value <= limit << 8) obj->state += 3;
}

void setStopDepth(MenuObject *obj, int value) {
    obj->value = value << 8;
    obj->state += 2;
}

void growStopPart(MenuObject *obj, int limit, int speed) {
    int steps;
    limit <<= 8;
    if (obj->value < limit) {
        obj->value += speed;
        steps = limit / speed;
        obj->x += 0x100000 / steps;
        obj->y += 0x100000 / steps;
        ((TitlePart *)obj->parts)->sprite.rotation += 0x168000 / steps;
    } else {
        obj->state += 3;
    }
}

void shrinkStopPart(MenuObject *obj, int limit, int speed) {
    int steps;
    limit <<= 8;
    if (obj->value > limit) {
        obj->value -= speed;
        steps = (0x6000 - limit) / speed;
        obj->x -= 0x100000 / steps;
        obj->y -= 0x100000 / steps;
        ((TitlePart *)obj->parts)->sprite.rotation += 0x168000 / steps;
        if (obj->value < limit) obj->value = limit;
        if (obj->x < 0) {
            obj->x = 0;
            obj->y = 0;
        }
        if (((TitlePart *)obj->parts)->sprite.rotation >= 0x168000) {
            ((TitlePart *)obj->parts)->sprite.rotation = 0;
        }
    } else {
        obj->state += 3;
    }
}

void waitStopFrames(MenuObject *obj, int frames) {
    if (obj->unknown < frames) {
        obj->unknown++;
    } else {
        obj->unknown = 0;
        obj->state += 2;
    }
}

void uploadStopTexture(MenuObject *obj, int index) {
    gStopTextureCounter = 888;
    uploadMenuTim(gMenuResources[index]);
    obj->state += 2;
}
