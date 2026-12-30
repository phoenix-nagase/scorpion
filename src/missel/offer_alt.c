#include "offer_step.h"

int gShopSlot;
extern int gShopLastSlot, gShopLastPhase;

void updateShopSlotOffer(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups; /* FAKE(var): used by OPEN_OFFER */
    if (gShopState == 2 || gShopExit || gShopSlot == 127) {
        destroyMenuGroup(task);
        return;
    }
    gShopLastSlot = gShopSlot;
    gShopLastPhase = gShopPhase;
    if (*(volatile int *)&task->state[4] != gShopSlot && gShopSlot != -1) { /* FAKE(expr): read the cached slot first */
        task->flags = 0;
        task->state[4] = gShopSlot;
    }
    switch (task->flags) {
    OPEN_OFFER();
    case 4:
        if (task->state[2] && task->visible) {
            OFFER_PRICE();
        }
        break;
    }
}
