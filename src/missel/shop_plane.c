#include "selection_transform.h"

int gShopPhase, gShopSlot, gShopState, gShopExit, gShopWidgetIndex;
extern int gShopGrades[], gShopPrices[];
extern volatile u16 gSelectionPadHeld[];
extern void destroyMenuGroup(SelectionTask *), resetSelectionStream(void);
extern void createOfferPanel(short, short, int, int, int, int, int);
extern int loadSelectionModel(int, int, unsigned);
#define TURN(mask) ((gSelectionPadHeld[1] & (mask)) && (gSelectionPadHeld[1] & 2) && (gSelectionPadHeld[1] & 1))

void updateShopPlane(SelectionTask *task) {
    SelectionModelGroup *g = (SelectionModelGroup *)task->groups;
    task->groups->nodes->flags = 1;
    if (gShopPhase == 1) {
        if (task->state[0] != gShopSlot) {
            task->flags = 0;
            task->state[0] = gShopSlot;
        }
        gShopExit = 0;
        switch (task->flags) {
        case 0:
            g->position.x = 186;
            g->position.y = 137;
            g->position.z = 360;
            g->rotation.x = 0x1086;
            g->rotation.y = 0x33B0;
            g->rotation.z = 0;
            g->spin.y = 8;
            task->visible = 0;
            task->state[1] = gShopSlot;
            if ((unsigned)task->state[1] < 23) {
                task->flags++;
                resetSelectionStream();
                createOfferPanel(-300, -180, 1, gShopSlot, 0, gShopGrades[gShopWidgetIndex], gShopPrices[gShopWidgetIndex]);
                gShopExit = 1;
            }
            break;
        case 1:
            task->flags += loadSelectionModel(task->state[1], 1, 0x400);
            break;
        case 2:
            task->active = 1;
            task->visible = 1;
            break;
        }
        if (TURN(0x8000)) g->rotation.y -= 45;
        if (TURN(0x2000)) g->rotation.y += 22;
        if (TURN(0x1000)) g->rotation.x += 22;
        if (TURN(0x4000)) g->rotation.x -= 22;
        if (TURN(8)) g->rotation.z += 22;
        if (TURN(4)) g->rotation.z -= 22;
    } else {
        task->visible = 0;
        task->active = 0;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
