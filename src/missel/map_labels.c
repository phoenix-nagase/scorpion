#include "selection_transform.h"

int gMapPhase;
extern void destroyMenuGroup(SelectionTask *);
extern int *gSelectionState;
extern int gMapRewards[];

void updateMapLayer(SelectionTask *task) {
    if (gMapPhase == 3) task->visible = 1;
    else task->visible = 0;
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}

typedef struct { short type, flags, x, y; int attr[2]; u16 width; short other[5]; } ShopPart;
typedef struct { int count[7]; MissionPoint offsets[7]; ShopPart *parts[14]; } MapLabels;
typedef struct { int attr; MissionPoint pos, origin, pivot; } ShopBody;
extern MapLabels gMapLabelTable[];
extern ShopBody gMapLabelBody;
short gMapLabelId;
extern SelectionTask *createMenuSpriteGroup(short, ShopBody *, unsigned, ShopPart *);

void createMapLabels(int id, short x, short y) {
    ShopPart parts[14];
    int i, j, k = 0;
    int count; short width;
    SelectionTask *task;
    for (i = 0; i < 7; i++) {
        count = gMapLabelTable[id].count[i];
        width = 0;
        for (j = 0; j < count; j++) {
            ShopPart *part = gMapLabelTable[id].parts[k];
            parts[j] = *part;
            parts[j].x = width;
            width += part->width;
            k++;
        }
        gMapLabelBody.origin.x = gMapLabelTable[id].offsets[i].x;
        gMapLabelBody.origin.y = gMapLabelTable[id].offsets[i].y;
        task = createMenuSpriteGroup(gMapLabelId, &gMapLabelBody, count, parts);
        task->priority = 50;
        task->state[0] = x;
        task->state[1] = y;
        task->state[2] = gMapRewards[id] * gSelectionState[0x140 / 4] / 100;
    }
}
