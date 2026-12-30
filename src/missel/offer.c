#include "offer_step.h"

void updateShopOffer(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    if (gShopState != 2 && !gShopExit && gShopPhase == 3 && gShopChoice) {
        if (gShopState == 4) g->velocity.x = -3;
        switch (task->flags) {
        OPEN_OFFER();
        case 4:
            if (gShopState == 4) {
                g->velocity.x = -3;
                task->state[0] -= 3;
            } else if (task->state[2]) {
                OFFER_PRICE();
            }
            break;
        case 5:
            break;
        }
    } else destroyMenuGroup(task);
}
