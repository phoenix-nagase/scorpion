#include "selection_transform.h"

int gShopState;
extern void destroyMenuGroup(SelectionTask *);
extern int *gSelectionState;
extern void createShopLabels(int, short, short);

void expandShopPanel(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x = -300;
        g->position.y = -180;
        g->scale.x = 256;
        g->scale.y = 256;
        g->growth.x = 256;
        g->growth.y = 0;
        createShopLabels(gSelectionState[0x1a8 / 4] - 1, g->position.x, g->position.y);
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
            task->flags++;
        }
        break;
    case 3:
        if (gShopState == 4) g->velocity.x = -3;
        break;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
