#include "selection_transform.h"

int gShopPhase, gShopState, gShopChoice, gShopExit;
extern void destroyMenuGroup(SelectionTask *);

void expandShopHint(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    if (gShopPhase == 3 && gShopChoice) {
        switch (task->flags) {
        case 0:
            g->position.x = task->state[0];
            g->position.y = task->state[1];
            g->origin.x = 16;
            g->origin.y = 8;
            g->pivot.x = 16;
            g->pivot.y = 16;
            g->scale.x = 0;
            g->scale.y = 0;
            g->growth.x = 256;
            g->growth.y = 256;
            task->flags++;
            break;
        case 1:
            if (g->scale.x >= 4096) {
                g->scale.x = 4096;
                g->scale.y = 4096;
                g->growth.x = 0;
                g->growth.y = 0;
                task->flags++;
            }
            break;
        case 2: break;
        }
    } else destroyMenuGroup(task);
    if (gShopState == 2 || gShopState == 4 || gShopExit) destroyMenuGroup(task);
}
