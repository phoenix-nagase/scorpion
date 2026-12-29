#include "selection_transform.h"

int gShopState, gShopClock;
SelectionSpriteGroup *gShopParent;
extern void destroyMenuGroup(SelectionTask *);

void animateShopChild(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    g->origin = gShopParent->position;
    if (task->state[2]) {
        task->state[2]--;
        switch (task->state[1]) {
        case 0:
            g->velocity.x = task->state[3];
            g->velocity.y = task->state[4];
            g->growth.x = task->state[5];
            g->growth.y = task->state[6];
            g->spin = task->state[7];
            break;
        case 1:
            if (!(gShopClock & 3)) {
                g->velocity.x += task->state[3];
                g->velocity.y += task->state[4];
                g->growth.x += task->state[5];
                g->growth.y += task->state[6];
                g->spin += task->state[7];
            }
            break;
        }
    } else {
        g->velocity.x = 0;
        g->velocity.y = 0;
        g->growth.x = 0;
        g->growth.y = 0;
        g->spin = 0;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
