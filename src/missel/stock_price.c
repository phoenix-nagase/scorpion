#include "stock.h"
#include "selection_transform.h"

int gStockState, gStockChanged, gStockIndex, gStockTimer, gStockConfirm;
extern unsigned gSelectionFrames;
extern void destroyMenuGroup(SelectionTask *);
extern void playSelectionSound(int, int);
extern void func_8003F638(int, int, int, int, int, int, int, int, int, int);
extern void func_8003F8B0(int, int, int, int, int);

#define COLOR(id) func_8003F638(27, 64, 112, 12, 16, 320, id, 4096, 0, 127)
#define PRICE(y, v) func_8003F8B0(task->state[0] + 128, task->state[1] + y, (v) * 100, 9, 0)

void func_8003A0A4(SelectionTask *task) {
    SelectionSpriteGroup *group = (SelectionSpriteGroup *)task->groups;
    if (gStockState == 2 || gStockChanged || (((volatile CampaignState *)gSelectionState)->progress[4] & 0x40000) /* FAKE(expr): keep campaign loads in their branch */
        || (gStockOwned == 1 && STOCK(gStockIndex).kind == 1) || gStockTimer >= 150) {
        destroyMenuGroup(task);
        return;
    }
    switch (task->flags) {
    case 0:
        group->position.x = task->state[0];
        group->position.y = task->state[1];
        task->flags++;
        break;
    case 1:
        COLOR(496);
        PRICE(16, task->state[2]);
        PRICE(35, task->state[3]);
        if (task->state[5]) COLOR(497);
        PRICE(61, task->state[4]);
        if (gStockConfirm) {
            task->state[7] = (task->state[3] / 150) * task->state[7];
            task->flags++;
        }
        break;
    case 2:
        if (!(gSelectionFrames & 3)) {
            if (task->state[7] > 0) playSelectionSound(9, gSelectionFrames % 3);
            else playSelectionSound(11, gSelectionFrames % 3);
        }
        task->state[2] += task->state[7];
        if (task->state[7] > 0) COLOR(496);
        else COLOR(497);
        PRICE(16, task->state[2]);
        PRICE(35, 0);
        if (task->state[5]) COLOR(497);
        PRICE(61, 0);
        break;
    }
}
