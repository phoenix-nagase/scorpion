#include "selection_task.h"

int gShopState;
extern void destroyMenuGroup(SelectionTask *);

void closeShopTask(SelectionTask *task) {
    if (gShopState == 2) destroyMenuGroup(task);
}
