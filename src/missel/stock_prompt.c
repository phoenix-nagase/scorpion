#include "stock.h"
#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gStockState, gStockChanged, gStockIndex, gStockTimer, gStockConfirm;
extern void destroyMenuGroup(SelectionTask *);

void animateStockPrompt(SelectionTask *task) {
    SelectionSpriteGroup *g;
    if (gStockState == 2 || gStockChanged || (({ __asm__(""); gSelectionState->progress[4] & 0x40000; }) /* FAKE(asm): load mode mask after branch */) ||
        (gStockOwned == 1 && STOCK(gStockIndex).kind == 1)) {
        destroyMenuGroup(task);
        return;
    }
    if (gStockTimer >= 150) destroyMenuGroup(task);
    g = (SelectionSpriteGroup *)task->groups;
    switch (task->flags) {
    case 0:
        if (gStockConfirm) task->flags++;
        break;
    case 1:
        g->velocity.x = 1;
        *(short *)&g->spin = -1;
        task->state[0] = 0;
        task->flags++;
        break;
    case 2:
        if (task->state[0]++ >= 118) {
            g->velocity.x = 0;
            *(short *)&g->spin = 0;
        }
        break;
    }
}
