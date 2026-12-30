#include "selection_transform.h"

int gMapPhase, gMapTargetChanged;
volatile int *gMapSource, *gMapTarget;
extern void destroyMenuGroup(SelectionTask *);
#include "campaign.h"
extern volatile CampaignState *gSelectionState;
extern void createMapLabels(int, short, short);
extern unsigned gSelectionFrames;
extern u8 gSelectionMapSiteStatus[];
extern u16 gMapModeOne[], gMapModeOther[], gMapModeZero[], gMapFreeSelection[];
extern void func_80028160(int, int, u16 *);

void func_8002EC04(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    u16 *label;
    if (gMapPhase == 2) {
        destroyMenuGroup(task);
        return;
    }
    if (gMapPhase == 1) g->velocity.x = -8;
    if (task->state[7]++ < 90) {
        if (gSelectionState->field11C) {
            if (gSelectionState->field11C == 1) label = gMapModeOne;
            else label = gMapModeOther;
        } else label = gMapModeZero;
        func_80028160(432, 432, label);
    }
    if ((gSelectionState->progress[4] & 0x20000) && gSelectionFrames % 12 < 6 && task->state[6]++ < 120)
        func_80028160(48, 432, gMapFreeSelection);
    if (!gMapPhase) {
        if (*gMapTarget == 13 || *gMapTarget == 14 || *gMapSource == 14) {
            g->position.x = -288;
            g->position.y = 101;
        } else {
            g->position.x = -288;
            g->position.y = -186;
        }
    }
    switch (task->flags) {
    case 0:
        if (gSelectionMapSiteStatus[*gMapTarget] == 4 || gSelectionMapSiteStatus[*gMapTarget] == 3) {
            task->flags++;
            g->scale.x = 256;
            g->scale.y = 256;
            g->growth.x = 256;
            g->growth.y = 0;
        }
        break;
    case 1:
        if (g->scale.x + g->growth.x >= 4096) {
            g->scale.x = 4096;
            g->growth.x = 0;
            g->growth.y = 512;
            task->flags++;
        }
        break;
    case 2:
        if (g->scale.y + g->growth.y >= 4096) {
            g->growth.y = 0;
            g->scale.y = 4096;
        }
        break;
    }
    if (*gMapTarget == *gMapSource || !*gMapTarget) task->visible = 0;
    else if (gMapTargetChanged) {
        if (gSelectionMapSiteStatus[*gMapTarget] == 4 || gSelectionMapSiteStatus[*gMapTarget] == 3 ||
            (gSelectionState->progress[4] & 0x20000)) {
            createMapLabels(*gMapTarget - 1, g->position.x, g->position.y);
            task->visible = 1;
        } else {
            task->visible = 0;
            task->flags = 0;
            g->scale.x = 0;
            g->scale.y = 0;
        }
    }
}
