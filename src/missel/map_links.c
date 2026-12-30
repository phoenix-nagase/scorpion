#include "selection_transform.h"

int gMapPhase, gMapRouteDirty;
short gMapOffsetX, gMapOffsetY;
volatile int *gMapTarget;
extern unsigned gSelectionFrames;
extern u8 gMapVisibleSites[], gMapVisibleLinks[], gSelectionMapLinkStatus[];
extern void destroyMenuGroup(SelectionTask *);

void updateMapLink(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    g->position.x = gMapOffsetX + task->state[0];
    g->position.y = gMapOffsetY + task->state[1];
    g->rotation = task->state[3];
    if (gMapRouteDirty && g->fields[0] != gMapVisibleLinks[task->mode]) task->flags = 0;
    g->fields[0] = gMapVisibleLinks[task->mode];
    task->visible = 0;
    if (gMapVisibleLinks[task->mode]) task->visible = 1;
    switch (gSelectionMapLinkStatus[task->mode]) {
    case 1:
        switch (task->flags) {
        case 0:
            task->flags++;
            g->scale.x = 0;
            break;
        case 1:
            if (g->scale.x < (short)task->state[2]) g->scale.x += 64;
            if (g->scale.x > (short)task->state[2]) g->scale.x -= 64;
            if (__builtin_abs(g->scale.x - (short)task->state[2]) < 64) {
                g->scale.x = (short)task->state[2];
                task->flags++;
            }
            break;
        case 2:
            break;
        }
        break;
    case 2:
    case 3:
        task->visible = 1;
        g->scale.x = task->state[2];
        break;
    }
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
