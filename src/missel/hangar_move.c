#include "selection_transform.h"

int gHangarIndex; int gHangarChanged, gHangarState;
extern void destroyMenuGroup(SelectionTask *);

void func_80038858(SelectionTask *task) {
    SelectionModelGroup *g = (SelectionModelGroup *)task->groups;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x = (task->state[0] - 1 + gHangarIndex) << 10;
        break;
    case 1:
        if (gHangarChanged) g->position.x = (task->state[0] - 1 + gHangarIndex) << 10;
        break;
    }
    if (gHangarState == 2) destroyMenuGroup(task);
}

void func_800388E4(SelectionTask *task) {
    if (gHangarState == 2) destroyMenuGroup(task);
}
