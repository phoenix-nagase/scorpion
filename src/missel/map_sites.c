#include "selection_transform.h"

int gMapPhase, gMapRouteDirty;
short gMapOffsetX, gMapOffsetY;
volatile int *gMapTarget;
extern unsigned gSelectionFrames;
extern u8 gMapVisibleSites[], gMapVisibleLinks[], gSelectionMapLinkStatus[];
extern void destroyMenuGroup(SelectionTask *);

void func_8002FC0C(SelectionTask *task) {
    SelectionSpriteGroup *g;
    task->visible = 0;
    if (gMapVisibleSites[task->state[3]]) task->visible = 1;
    g = (SelectionSpriteGroup *)task->groups;
    switch (task->state[2]) {
    case 0:
        task->visible = 0;
        break;
    case 1:
        break;
    case 3:
        if (gMapVisibleSites[task->state[3]] && !gMapPhase) task->visible = (gSelectionFrames >> 3) & 1;
        break;
    case 4:
        if (gMapVisibleSites[task->state[3]] && !gMapPhase) task->visible = (gSelectionFrames >> 5) & 1;
        else task->visible = 1;
        break;
    case 2:
    case 5:
    case 6:
    case 7:
        task->visible = 1;
        break;
    }
    g->position.x = gMapOffsetX + task->state[0];
    g->position.y = gMapOffsetY + task->state[1];
    switch (task->flags) {
    case 0:
        if (task->state[3] == *gMapTarget) {
            task->flags++;
            g->scale.x = 0;
            g->scale.y = 0;
            g->growth.x = 64;
            g->growth.y = 64;
            if (task->state[2] == 6) {
                g->rotation = -737280;
                g->spin = 11520;
            }
        } else task->flags += 2;
        break;
    case 1:
        if (g->scale.x + g->growth.x >= 4096) {
            g->scale.x = 4096;
            g->scale.y = 4096;
            g->growth.x = 0;
            g->growth.y = 0;
            g->rotation = 0;
            g->spin = 0;
            task->flags++;
        }
        break;
    case 2:
        break;
    }
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
