#include "selection_transform.h"

typedef struct { short type, flags, x, y; int attr[2]; u16 width; short other[5]; } ShopPart;
typedef struct { int count[3]; MissionPoint offsets[3]; ShopPart *parts[11]; } ShopLabels;
typedef struct { int attr; MissionPoint pos, origin, pivot; } ShopBody;
extern ShopLabels gShopLabelTable[];
extern ShopBody gShopLabelBody;
extern ShopPart gShopLabelFrame;
short gShopLabelId, gShopFrameId;
extern SelectionTask *createMenuSpriteGroup(short, ShopBody *, unsigned, ShopPart *);

void createShopLabels(int id, short x, short y) {
    ShopPart parts[11];
    int i, j, k = 0;
    int count; short width;
    SelectionTask *task;
    for (i = 0; i < 3; i++) {
        count = gShopLabelTable[id].count[i];
        if (!count) continue;
        width = 0;
        for (j = 0; j < count; j++) {
            ShopPart *part = gShopLabelTable[id].parts[k];
            parts[j] = *part;
            parts[j].x = width;
            width += part->width;
            k++;
        }
        gShopLabelBody.origin.x = gShopLabelTable[id].offsets[i].x;
        gShopLabelBody.origin.y = gShopLabelTable[id].offsets[i].y;
        task = createMenuSpriteGroup(gShopLabelId, &gShopLabelBody, count, parts);
        task->priority = 50;
        task->state[0] = x;
        task->state[1] = y;
        task->state[2] = i;
    }
    task = createMenuSpriteGroup(gShopFrameId, &gShopLabelBody, 1, &gShopLabelFrame);
    task->priority = 50;
    task->state[0] = 0xFEEE;
    task->state[1] = 0xFF2E;
}
