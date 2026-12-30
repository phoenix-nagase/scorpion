#include "wheel_motion.h"

void blinkShopWheel(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    g->origin = gShopParent->position;
    if (gSelectionFrames % 28 < 14) task->visible = 1;
    else task->visible = 0;
    if (task->flags >= 2) {
        RUN_WHEEL_MOTION();
    }
    switch (task->flags) {
    case 0:
        task->flags++;
        g->scale.x = 0;
        g->scale.y = 0;
        g->growth.x = 256;
        g->growth.y = 256;
        break;
    case 1:
        if (g->scale.x + g->growth.x >= 4096) {
            g->scale.x = 4096;
            g->scale.y = 4096;
            g->growth.x = 0;
            g->growth.y = 0;
            task->flags++;
        }
        break;
    case 2:
        playSelectionSound(5, 0);
        g->fields[0] = 90;
        task->flags++;
        break;
    case 3:
        if (--g->fields[0] < 0) {
            task->flags++;
            createWheelIcon((int)g, task->state[0], task->mode);
        }
        break;
    case 4:
        break;
    }
    if (gShopState == 2) destroyMenuGroup(task);
}
