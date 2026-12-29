#include "selection_transform.h"

int gShopState;
extern void destroyMenuGroup(SelectionTask *);

#define TRACK_PARENT() \
    g = (SelectionSpriteGroup *)task->groups; \
    parent = (SelectionSpriteGroup *)task->state[3]; \
    g->position = parent->position; \
    g->position.x += parent->origin.x; \
    g->position.y += parent->origin.y; \
    g->position.x += task->state[0]; \
    g->position.y += task->state[1]

void updateWheelMarker(SelectionTask *task) {
    SelectionSpriteGroup *g, *parent;
    if (gShopState == 2 || gShopState == 4) destroyMenuGroup(task);
    TRACK_PARENT();
    switch (task->flags) {
    case 0:
        task->flags++;
        g->rotation = task->state[2];
        g->scale.y = 0;
        break;
    case 1:
        if (--task->state[4] < 0) {
            g->growth.y = 256;
            task->flags++;
        }
        break;
    case 2:
        if (g->scale.y + g->growth.y >= 4096) {
            g->scale.y = 4096;
            g->growth.y = 0;
        }
        break;
    }
}

void updateWheelIcon(SelectionTask *task) {
    SelectionSpriteGroup *g, *parent;
    TRACK_PARENT();
    switch (task->flags) {
    case 0:
        task->flags++;
        g->rotation = task->state[2];
        g->scale.x = 2048;
        g->scale.y = 0;
        break;
    case 1:
        if (--task->state[4] < 0) {
            g->growth.y = 64;
            task->flags++;
        }
        break;
    case 2:
        if (g->scale.y + g->growth.y >= 1024) {
            g->scale.y = 1024;
            g->growth.y = 0;
        }
        break;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
