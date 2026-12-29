#include "selection_transform.h"
int gMapPhase;
SelectionTask *gMapPointerTarget;
extern void destroyMenuGroup(SelectionTask *);

void updateMapPointer(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    SelectionSpriteGroup *src = (SelectionSpriteGroup *)gMapPointerTarget->groups;
    if (gMapPointerTarget->flags == 1) {
        g->position.x = src->position.x;
        g->position.y = src->position.y;
        task->visible = 1;
    } else task->visible = 0;
    if (gMapPhase == 1 || gMapPhase == 2) destroyMenuGroup(task);
}
