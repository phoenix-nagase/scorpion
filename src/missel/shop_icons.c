#include "selection_task.h"

extern SelectionTask *createMenuSpriteGroup(short, void *, unsigned, void *);
extern u8 gShopIconFrame[], gShopIconAltFrame[], gSelectionWheelBody[], gShopIndicatorPart[];
extern u8 gShopIconCounts[];
extern void *gShopIconParts[];
short gShopCallbackC58, gShopCallbackC4C, gShopCallbackC50, gShopCallbackC54;
extern int gShopGrades[], gShopPrices[];
extern SelectionTask *gSelectionWidgets[];

SelectionTask *createShopIcon(int icon, int index, int slot, int a, int b) {
    SelectionTask *task;
    if (icon < 93) {
        if (icon == 2) {
            task = createMenuSpriteGroup(gShopCallbackC58, gShopIconFrame, gShopIconCounts[icon], gShopIconParts[icon]);
            task->priority = 20;
            task->mode = index;
            task->state[0] = icon;
        } else {
            task = createMenuSpriteGroup(gShopCallbackC4C, gShopIconFrame, gShopIconCounts[icon], gShopIconParts[icon]);
            task->priority = 20;
            task->mode = index;
            task->state[0] = icon;
            gShopGrades[slot] = a;
            gShopPrices[slot] = b;
        }
    } else if (icon < 105) {
        task = createMenuSpriteGroup(gShopCallbackC50, gShopIconAltFrame, gShopIconCounts[icon], gShopIconParts[icon]);
        task->priority = 20;
        task->mode = index;
        task->state[0] = icon;
    } else {
        task = createMenuSpriteGroup(gShopCallbackC50, gSelectionWheelBody, gShopIconCounts[icon], gShopIconParts[icon]);
        task->priority = 20;
        task->mode = index;
        task->state[0] = icon;
    }
    return task;
}

SelectionTask *createShopIndicator(int index) {
    SelectionTask *task = createMenuSpriteGroup(gShopCallbackC54, gSelectionWheelBody, 1, gShopIndicatorPart);
    task->priority = 30;
    task->state[3] = (int)gSelectionWidgets[index]->groups;
    return task;
}
