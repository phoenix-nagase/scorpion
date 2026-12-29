#include "selection_transform.h"

int gShopPhase, gShopState;
extern void destroyMenuGroup(SelectionTask *);

void animateShopBanner(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    if (gShopPhase != 3) {
        switch (task->flags) {
        case 0:
            g->position.x = -276;
            g->position.y = -204;
            g->origin.x = 56;
            g->origin.y = 64;
            task->visible = 0;
            task->state[0] = 16;
            task->flags++;
            break;
        case 1:
            if (--task->state[0] < 0) task->flags++;
            break;
        case 2:
            task->visible = 1;
            g->scale.y = 0;
            g->growth.y = 256;
            task->flags++;
            break;
        case 3:
            if (g->scale.y + g->growth.y >= 4096) {
                g->scale.y = 4096;
                g->growth.y = 0;
                task->state[0] = 30;
                task->flags++;
            }
            break;
        case 4:
            if (--task->state[0] < 0) task->flags++;
            break;
        case 5:
            g->growth.y = -256;
            task->flags++;
            break;
        case 6:
            if (g->scale.y + g->growth.y <= 0) destroyMenuGroup(task);
            break;
        }
    } else task->visible = 0;
    if (gShopState == 2) destroyMenuGroup(task);
}
