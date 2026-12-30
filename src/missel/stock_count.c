#include "stock.h"
#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gStockState;
extern void destroyMenuGroup(SelectionTask *);

typedef struct { int data[5]; TitleSprite *sprite; int fields[2]; } StockCountNode;
void updateStockCount(SelectionTask *task) {
    SelectionGroup *group = task->groups;
    StockCountNode *nodes;
    int i;
    register u8 color __asm__("$5"); /* FAKE(asm): keep tint in a1 */
    u8 pad[8]; /* FAKE(pad): preserve loop workspace */
    group->count = gStockOwned;
    nodes = (StockCountNode *)group->nodes;
    if (gStockState == 2) {
        group->count = 8;
        destroyMenuGroup(task);
        return;
    }
    color = 127;
    if (gStockOwned == gStockLimit) color = 60;
    i = 0;
    if (gStockOwned > 0) {
        TitleSprite **slot = &nodes->sprite;
        do {
            (*slot)->r = color;
            (*slot)->g = color;
            (*slot)->b = color;
            i++;
            slot += 8;
        } while (i < gStockOwned);
    }
}
