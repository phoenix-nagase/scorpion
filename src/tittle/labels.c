#include "title_object.h"

typedef struct {
    int flags;
    int x, y;
    const void *data;
} TitleLabel;
extern TitleLabel gTitleLabels[], gTitleLabelList[];
extern int gTitleLabelCount;
extern const void *gTitleLabelData[];
extern int gMenuScriptError;
extern const int *gTitleScriptTable[];

void initTitleLabel(MenuObject *obj, MenuObject *parent, const int *code, const void *data) {
    TitleLabel *label = &gTitleLabels[gTitleLabelCount];
    gTitleLabelCount++;
    if (!label) {
        gMenuScriptError = 10;
        return;
    }
    label->flags = 4;
    label->x = label->y = 0;
    label->data = data;
    obj->flags = 1;
    obj->mode = 7;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 1;
    obj->parts = label;
}

void initTitleLabels(MenuObject *obj, MenuObject *parent) {
    int i;
    obj->flags = 1;
    obj->mode = 6;
    INIT_TITLE_SCRIPT(obj, parent, gTitleScriptTable[10]);
    obj->count = 8;
    obj->parts = gTitleLabelList;
    for (i = 0; i < 8; i++) {
        gTitleLabelList[i].flags = 4;
        gTitleLabelList[i].x = gTitleLabelList[i].y = 0;
        gTitleLabelList[i].data = gTitleLabelData[i];
    }
    for (i = 5; i < 8; i++) {
        gTitleLabelList[i].flags &= ~4;
    }
}
