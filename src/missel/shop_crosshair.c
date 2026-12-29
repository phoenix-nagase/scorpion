#include "selection_transform.h"

int gShopPhase, gShopState;
extern void destroyMenuGroup(SelectionTask *);

void updateShopCrosshair(SelectionTask *task) {
    SelectionLineGroup *line = (SelectionLineGroup *)task->groups;
    SelectionSpriteGroup *sprite;
    if (!gShopPhase) task->visible = 0;
    else {
        task->visible = 1;
        sprite = (SelectionSpriteGroup *)((SelectionTask *)task->state[0])->groups;
        switch (task->state[1]) {
        case 0:
            line->start.x = sprite->position.x - 1;
            line->end.x = sprite->position.x + 1;
            line->start.y = -240;
            line->end.y = 240;
            break;
        case 1:
            line->start.x = -320;
            line->end.x = 320;
            line->start.y = sprite->position.y - 1;
            line->end.y = sprite->position.y + 1;
            break;
        }
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
