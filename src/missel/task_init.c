#include "selection_task.h"

SelectionTask *initSelectionTask(SelectionTask *task) {
    task->type = 0;
    task->callback = 0;
    task->visible = 1;
    task->active = 1;
    task->priority = 0;
    task->layer = 0;
    task->count = 0;
    task->groups = 0;
    task->flags = 0;
    task->mode = 0;
    task->state[0] = 0;
    task->state[1] = 0;
    task->state[2] = 0;
    task->state[3] = 0;
    task->state[4] = 0;
    task->state[5] = 0;
    task->state[6] = 0;
    task->state[7] = 0;
    return task;
}
