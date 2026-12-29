#include "selection_transform.h"

int gShopPhase, gShopState;
extern void destroyMenuGroup(SelectionTask *);

void revealShopLabel(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    if (gShopPhase == 0 || gShopPhase == 2) {
        switch (task->flags) {
        case 0:
            g->position.x = task->state[0];
            g->position.y = task->state[1];
            task->visible = 0;
            task->state[3] = task->state[2] * 7 + 64;
            task->flags++;
            break;
        case 1:
            if (--task->state[3] < 0) task->flags++;
            break;
        case 2:
            task->visible = 1;
            g->scale.x = 0;
            g->growth.x = 256;
            task->flags++;
            break;
        case 3:
            if (g->scale.x + g->growth.x >= 4096) {
                g->scale.x = 4096;
                g->growth.x = 0;
            }
            break;
        }
    } else {
        task->visible = 0;
        task->flags = 0;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
