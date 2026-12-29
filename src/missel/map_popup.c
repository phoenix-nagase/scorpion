#include "selection_task.h"

typedef struct { int attr; short x, y, x1, y1, a, b; } PriceBody;
typedef struct { short type, flags, x, y; int data[4]; short cx, cy; } PricePart;
extern PricePart gMapPopupFrame, gMapPopupLabelA, gMapPopupLabelB;
extern PriceBody gMapPopupBody;
short gMapPopupId;
extern SelectionTask *createMenuSpriteGroup(short, PriceBody *, unsigned, PricePart *);

#define PLACE(i, def, kind, px, py) \
    parts[i] = def; \
    parts[i].type = kind; \
    parts[i].x = px; \
    parts[i].y = py

void createMapPopup(short x, short y, int mode) {
    PricePart parts[6];
    PriceBody body;
    SelectionTask *task;
    int count;
    PLACE(0, gMapPopupFrame, 8, 0, 0);
    count = 1;
    switch (mode) {
    case 0:
        PLACE(1, gMapPopupLabelA, 1, 8, 36);
        count = 2;
        break;
    case 1:
        PLACE(1, gMapPopupLabelB, 1, 8, 36);
        count = 2;
        break;
    case 2:
        PLACE(1, gMapPopupLabelA, 1, 8, 16);
        PLACE(2, gMapPopupLabelB, 1, 8, 56);
        count = 3;
        break;
    }
    body = gMapPopupBody;
    body.x = x;
    body.y = y;
    task = createMenuSpriteGroup(gMapPopupId, &body, count, parts);
    task->priority = 40;
}
