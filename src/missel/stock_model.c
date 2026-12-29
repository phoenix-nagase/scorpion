#include "stock.h"
#include "selection_transform.h"

int gStockState, gStockIndex, gStockChanged;
extern void destroyMenuGroup(SelectionTask *);

void updateStockModel(SelectionTask *task) {
    SelectionModelGroup *g;
    if (gStockState == 2) {
        destroyMenuGroup(task);
        return;
    }
    g = (SelectionModelGroup *)task->groups;
    switch (task->flags) {
    case 0:
        task->flags++;
        g->position.x = (task->state[0] - 1 + gStockIndex) << 10;
        break;
    case 1:
        if (gStockChanged) g->position.x = (task->state[0] - 1 + gStockIndex) << 10;
        break;
    }
}

void updateStockVisibility(SelectionTask *task) {
    if (gStockState == 2) destroyMenuGroup(task);
    else if (task->state[0] && !STOCK(gStockIndex).kind) task->visible = 0;
    else task->visible = 1;
}
